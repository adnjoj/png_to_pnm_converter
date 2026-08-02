# PNG to PNM Converter

This C program converts a PNG image to a PNM file. It supports three different decompression backends – **zlib**, **libdeflate**, and **igzip** – which can be selected at compile time. The tool decodes the PNG chunks, inflates the image data using the chosen library, and writes the raw pixel data in the PNM format.

## Input/Output Format

The path to the input PNG file single PNG file is passed as the first argument. The generated PNM file will be written to the path, passed as the second argument.

## Select library

To select **zlib**, **libdeflate** or **igzip** when compiling add flag `-DZLIB`, `-DLIBDEFLATE` or `-DISAL` respectively.