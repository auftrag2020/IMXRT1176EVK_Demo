"""Convert a PDF to a text file, saved in the same folder with the ending .txt.

Usage:
  python util/pdf2txt.py -c C:/docs/manual.pdf    -> C:/docs/manual.txt (an old one is replaced)
  python util/pdf2txt.py                          choose the PDF in a window

Install the libraries once: python -m pip install -r requirements.txt
Prints "OK: ..." (exit code 0) or "FAILED: ..." with the reason (exit code 1).
Scanned pages are pictures without text, so nothing can be converted there.
"""
import argparse
import sys
from pathlib import Path


class Failed(Exception):
    """A problem with a reason the user can understand."""


def choose_pdf():
    try:
        import tkinter
        from tkinter import filedialog
    except ImportError:
        raise Failed("this Python cannot open a window. Use: pdf2txt.py -c <file.pdf>")

    window = tkinter.Tk()
    window.withdraw()
    window.attributes("-topmost", True)  # not hidden behind the editor
    name = filedialog.askopenfilename(title="PDF to convert", filetypes=[("PDF", "*.pdf")])
    window.destroy()
    if not name:
        raise Failed("no PDF chosen")
    return Path(name)


def convert(pdf):
    try:
        import pymupdf
    except ImportError:
        requirements = Path(__file__).resolve().parent.parent / "requirements.txt"
        raise Failed("PyMuPDF is missing. Install the libraries once:\n"
                     f'  & "{sys.executable}" -m pip install -r "{requirements}"')
    pymupdf.TOOLS.mupdf_display_errors(False)  # we print our own messages

    if not pdf.exists():
        raise Failed(f"file not found: {pdf}")
    if not pdf.is_file():
        raise Failed(f"this is a folder, not a PDF file: {pdf}")
    with open(pdf, "rb") as f:
        if b"%PDF-" not in f.read(1024):  # look inside: the ending alone proves nothing
            raise Failed(f"not a PDF file: {pdf}")

    txt = pdf.with_suffix(".txt")
    part = pdf.with_suffix(".txt.part")  # renamed at the end, so a failure leaves no half file
    empty = 0
    try:
        with pymupdf.open(pdf, filetype="pdf") as doc, open(part, "w", encoding="utf-8") as out:
            if doc.needs_pass:
                raise Failed(f"the PDF is protected with a password: {pdf}")
            pages = doc.page_count
            for number, page in enumerate(doc, 1):
                text = page.get_text(sort=True)  # sort: top to bottom, keeps table rows together
                empty += not text.strip()
                out.write(f"===== Page {number} of {pages} =====\n{text.rstrip()}\n\n")
                if number % 100 == 0:
                    print(f"{number} of {pages} pages", flush=True)
        if empty == pages:
            raise Failed(f"no text found, the PDF has only scanned pictures or is damaged: {pdf}")
        part.replace(txt)
    except pymupdf.FileDataError:
        raise Failed(f"the PDF is damaged: {pdf}")
    finally:
        part.unlink(missing_ok=True)

    print(f"OK: saved {txt} ({pages} pages)")
    if empty:
        print(f"{empty} pages have no text (empty or only pictures).")


def main():
    parser = argparse.ArgumentParser(description="Convert a PDF to a text file in the same folder.")
    parser.add_argument("-c", "--convert", metavar="PDF", type=Path,
                        help="the PDF to convert; without it, a window opens to choose one")
    parser.add_argument("pdf", nargs="?", type=Path, help="same as -c")
    args = parser.parse_args()
    try:
        convert(args.convert or args.pdf or choose_pdf())
    except Failed as e:
        sys.exit(f"FAILED: {e}")
    except PermissionError as e:
        sys.exit(f"FAILED: no access to {e.filename}. Is it open in another program?")
    except KeyboardInterrupt:
        sys.exit("FAILED: stopped by the user")
    except Exception as e:  # anything unexpected: one line instead of a long trace
        sys.exit(f"FAILED: {type(e).__name__}: {e}")


if __name__ == "__main__":
    main()
