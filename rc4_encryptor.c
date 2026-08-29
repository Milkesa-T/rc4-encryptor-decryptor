#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#define KEY "MalwareDevkey"
#define KEY_LENGTH 13
void rc4_init(uint8_t S[256])
{
    int j = 0;
    for (int i = 0; i < 256; i++)
    {
        S[i] = i;
    }
    for (int i = 0; i < 256; i++)
    {
        j = (j + S[i] + KEY[i % KEY_LENGTH]) % 256;
        uint8_t temp = S[i];
        S[i] = S[j];
        S[j] = temp;
    }
}
void rc4_crypt(uint8_t S[256], uint8_t *data, size_t length)
{
    int i = 0;
    int j = 0;
    for (size_t n = 0; n < length; n++)
    {
        i = (i + 1) % 256;
        j = (j + S[i]) % 256;
        uint8_t temp = S[i];
        S[i] = S[j];
        S[j] = temp;
        uint8_t k = S[(S[i] + S[j]) % 256];
        data[n] ^= k;
    }
}
int main(void)
{
    FILE *file;
    uint8_t *data;
    size_t file_size;

    /* Open file in binary read mode */
    file = fopen("file.txt", "rb");

    if (file == NULL)
    {
        perror("Error opening file.txt");
        return 1;
    }

    /* Find the file size */
    fseek(file, 0, SEEK_END);
    file_size = ftell(file);
    rewind(file);

    /* Allocate memory for the file */
    data = malloc(file_size);

    if (data == NULL && file_size > 0)
    {
        perror("Memory allocation failed");
        fclose(file);
        return 1;
    }

    /* Read the file into memory */
    if (file_size > 0)
    {
        size_t bytes_read = fread(data, 1, file_size, file);

        if (bytes_read != file_size)
        {
            perror("Error reading file");
            free(data);
            fclose(file);
            return 1;
        }
    }

    fclose(file);
    /* Initialize RC4 */
    uint8_t S[256];
    rc4_init(S);

    /* Encrypt the data */
    rc4_crypt(S, data, file_size);

    /* Open file in binary write mode */
    file = fopen("file.txt", "wb");

    if (file == NULL)
    {
        perror("Error opening file for writing");
        free(data);
        return 1;
    }
    /* Write encrypted data back to file */
    if (file_size > 0)
    {
        size_t bytes_written = fwrite(data, 1, file_size, file);
        if (bytes_written != file_size)
        {
            perror("Error writing file");
            free(data);
            fclose(file);
            return 1;
        }
    }
    fclose(file);
    free(data);
    printf("file.txt encrypted successfully.\n");
    
    return 0;
}
