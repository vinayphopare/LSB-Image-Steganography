# LSB-Image-Steganography
A C-based implementation of Least Significant Bit (LSB) Image Steganography for hiding and extracting secret messages in 24-bit BMP images.
🔐 LSB Image Steganography

<p align="center">
<img src="https://img.shields.io/badge/Language-C-blue?style=for-the-badge" />
<img src="https://img.shields.io/badge/Technique-LSB-brightgreen?style=for-the-badge" />
<img src="https://img.shields.io/badge/Image-24--Bit%20BMP-orange?style=for-the-badge" />
<img src="https://img.shields.io/badge/License-MIT-yellow?style=for-the-badge" />
</p>

Hide Data • Protect Privacy • Reveal Information

A C-based project that uses Least Significant Bit (LSB) Steganography to hide and retrieve secret messages inside 24-bit BMP images.

📌 Project Overview

This project explores how text data can be hidden inside an image using the Least Significant Bit (LSB) technique.

It supports both encoding and decoding operations through a simple command-line interface. The main idea is to store a secret message within image data and retrieve it later without making noticeable changes to the original image.

✨ Features
🔐 Hide a secret text file inside a BMP image.
🔓 Extract hidden messages from an encoded image.
🖼️ Supports 24-bit BMP image format.
📂 Includes file validation and error handling.
⚡ Uses bit-level operations to embed data.
💻 Simple command-line based execution.
🛠️ Technologies Used
C Programming Language
File Handling
Bit Manipulation
BMP Image Processing
Command-Line Interface
📁 Project Files

The project contains the following source files and sample data:

text
LSB-Image-Steganography/
│
├── main.c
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
│
└── README.md

🚀 Compilation

Use GCC to compile the source files:

bash
gcc main.c encode.c decode.c -o stego

▶️ Encoding

Encoding is used to hide a text file inside the original BMP image.

bash
./stego -e beautiful.bmp secret.txt stego.bmp


Input:

beautiful.bmp – Original image.
secret.txt – Message to be hidden.

Output:

stego.bmp – Image containing the hidden message.
▶️ Decoding

Decoding retrieves the hidden message from the encoded image.

bash
./stego -d stego.bmp output.txt


Input:

stego.bmp – Encoded image.

Output:

output.txt – Extracted message.
📚 Learning Outcomes

Working on this project helped explore and understand:

Bit Manipulation
Binary File Handling
Image Steganography
Data Hiding Techniques
File Input and Output Operations
Command-Line Programming
👨‍💻 Author

Your Name


Chemical Engineering Student

⭐ If you find this project interesting, feel free to explore the code and learn how LSB image steganography works.
