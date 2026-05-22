
# Huffman Compression on C Language

An implementation of Huffman Compression Algorithm.



## Compilation
gcc .\Compressor.c -o Compressor.exe  
  
gcc .\Decompressor.c -o Decompressor.exe
## Execution
.\Compressor.exe [FILENAME].[EXTENSION]  
  
.\Decompressor.exe [FILENAME].shul
## shul File  
This is a custom file used to save the necessary  
information about the original file before  
compression.  
The .shul's format is the next:  
  
- SHUL (identifier)
- [Original File's Extension Lenght]
- [Original File's Extension]
- [Character Frequency Table]
- [Amount of Valid Bits used for Compression]
- [Compressed Data]