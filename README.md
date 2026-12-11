# LSB Image Steganography

A C-based image steganography project that conceals a file within a BMP image using Least Significant Bit (LSB) encoding and retrieves the hidden file through decoding.

## Features

- **LSB Encoding** – Embed a file of any type into a BMP image by modifying the least significant bits of pixel data.
- **LSB Decoding** – Extract the embedded file from an encoded image.
- **Capacity Validation** – Check whether the carrier image has sufficient capacity to store the secret file.
- **Magic String Validation** – Identify encoded images by checking for a predefined magic string embedded in the image data before decoding.
- **Flexible Output** – Specify custom output filenames or use default filenames.

## Technologies Used

- C Programming Language
- File Operations
- Bitwise Operations
- Pointers and Structures

## Usage

### Encoding

```bash
./LSB_Steganography.exe -e <source_image.bmp> <secret_file.*> [output_image.bmp]
```

### Decoding

```bash
./LSB_Steganography.exe -d <encoded_image.bmp> [output_file_name.*]
```

### Options

| Option | Description |
|---|---|
| `-e` | Encoding mode |
| `-d` | Decoding mode |

### Arguments

| Argument | Description |
|---|---|
| `<source_image.bmp>` | Required source image with `.bmp` extension. |
| `<secret_file.*>` | File to be embedded, regardless of file type. |
| `<encoded_image.bmp>` | Encoded image used for decoding. |
| `[output_image.bmp]` | Optional output filename for the encoded image. |
| `[output_file_name.*]` | Optional output filename for the extracted file. |

## Working Principle

The project uses Least Significant Bit (LSB) steganography to conceal a file within BMP image data.

During encoding, the least significant bits of the carrier image's pixel data are modified to store the contents of the secret file bit by bit. During decoding, the embedded data is extracted and reconstructed into the original file.

## Build and Execution

```bash
make
```

## Requirements and Limitations

- Supports only **24-bit (24 bpp) uncompressed BMP images** as carrier images.
- The secret file can be of any file type.
- The carrier image must have sufficient capacity to store the secret file (i.e. carrier image must be more than 8 times the size of the secret file).
