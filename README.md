![image](https://github.com/vinayphopare/LSB-Image-Steganography/blob/main/banner.jpg.jpeg?raw=true)


# 🔐 LSB Image Steganography

**Hide Data • Protect Privacy • Reveal Information**

A C-based project that uses **Least Significant Bit (LSB) Steganography** to hide and retrieve secret messages inside 24-bit BMP images.

## 📌 Project Overview

This project explores how text data can be hidden inside an image using the Least Significant Bit (LSB) technique. It supports both encoding and decoding operations through a simple command-line interface. The main idea is to store a secret message within image data and retrieve it later without making noticeable changes to the original image.

## ✨ Features

- 🔐 Hide a secret text file inside a BMP image.
- 🔓 Extract hidden messages from an encoded image.
- 🖼️ Supports 24-bit BMP image format.
- 📂 Includes file validation and error handling.
- ⚡ Uses bit-level operations to embed data.
- 💻 Simple command-line based execution.

## 🛠️ Technologies Used

- C Programming Language
- File Handling
- Bit Manipulation
- BMP Image Processing
- Command-Line Interface

## 📁 Project Files

```text
LSB-Image-Steganography/
│
├── test_encode.c
├── encode.c
├── decode.c
├── encode.h
├── decode.h
├── common.h
├── types.h
│
├── beautiful.bmp
├── secret.txt
├── stego.bmp
├── output.txt
│
└── README.md
```

## 🚀 Compilation

Compile all C source files using GCC:

```bash
gcc *.c
```

This generates an executable named `a.out`.

## ▶️ Usage

### Encoding (Hiding a Message)

Use the following command to hide a secret text file inside a BMP image:

```bash
./a.out -e beautiful.bmp secret.txt stego.bmp
```

**Input:**
- `beautiful.bmp` – Original BMP image.
- `secret.txt` – Text file containing the secret message.

**Output:**
- `stego.bmp` – Image containing the hidden message.

### Decoding (Retrieving a Message)

Use the following command to extract the hidden message from the encoded image:

```bash
./a.out -d stego.bmp output.txt
```

**Input:**
- `stego.bmp` – Image containing the hidden message.

**Output:**
- `output.txt` – Extracted text message.

## 🔑 Magic String

The project uses a magic string to identify the encoded data during the decoding process:

```text
#*
```

## 📚 Learning Outcomes

Working on this project helped explore and understand:

- Bit Manipulation
- Binary File Handling
- Image Steganography
- Data Hiding Techniques
- File Input and Output Operations
- Command-Line Programming

## 👨‍💻 Author

**Vinay Phopare**
