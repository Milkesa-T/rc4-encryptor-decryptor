# RC4 File Encryptor and Decryptor

A C implementation of an RC4-based file encryption and decryption program.

## Objective

The objective of this project is to encrypt the contents of `file.txt`
using the RC4 stream cipher and restore the original contents using a
separate decryptor.

## Files

- `rc4_encryptor.c` - Encrypts `file.txt` using RC4.
- `rc4_decryptor.c` - Decrypts `file.txt` using the same RC4 key.

## How It Works

### Encryption

1. Open `file.txt` in binary read mode.
2. Determine the file size.
3. Allocate a memory buffer.
4. Read the file contents into the buffer.
5. Initialize the RC4 state using the predefined key.
6. Encrypt the buffer using the RC4 keystream.
7. Open `file.txt` in binary write mode.
8. Write the encrypted bytes back to the file.
9. Release the allocated memory.

### Decryption

The decryptor follows the same process using the same RC4 key.

Because RC4 is a symmetric stream cipher, applying the same keystream
operation to the ciphertext restores the original plaintext.

## Compilation

Compile the encryptor:

```bash
gcc -Wall -Wextra -std=c11 rc4_encryptor.c -o rc4_encryptor
