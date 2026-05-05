#include <stdio.h>
#include <stdint.h>
#include <string.h>

#define POLY 0x1021
#define INIT 0xFFFF

// Function to calculate CRC-CCITT
uint16_t crc_ccitt(const uint8_t *data, int len) {
    uint16_t crc = INIT;
    int i, j;

    for ( i = 0; i < len; i++) {
        crc ^= (data[i] << 8);
        for ( j = 0; j < 8; j++) {
            if (crc & 0x8000)
                crc = (crc << 1) ^ POLY;
            else
                crc <<= 1;
        }
    }
    return crc;
}

int main() {
    char input[200];
    uint8_t data[100];
    int count = 0;
    int i;

    printf("Enter data bytes:\n");
    fgets(input, sizeof(input), stdin);

    // Tokenize input string to extract hex bytes
    char *ptr = strtok(input, " ");
    while (ptr != NULL) {
        sscanf(ptr, "%hhx", &data[count]);
        count++;
        ptr = strtok(NULL, " ");
    }

    printf("\nOriginal Data: ");
    for ( i = 0; i < count; i++)
        printf("%02X ", data[i]);

    // Calculate CRC for the original data
    uint16_t crc = crc_ccitt(data, count);
    printf("\nCRC: %04X", crc);

    // Append CRC to the data (Big-Endian format)
    uint8_t tx[count + 2];
    memcpy(tx, data, count);
    tx[count] = (crc >> 8) & 0xFF;
    tx[count + 1] = crc & 0xFF;

    printf("\nData with CRC: ");
    for ( i = 0; i < count + 2; i++)
        printf("%02X ", tx[i]);

    // Verification - No Error
    uint16_t verify_crc = crc_ccitt(tx, count + 2);
    if (verify_crc == 0)
        printf("\nCRC verification passed (NO ERROR)");
    else
        printf("\nCRC verification failed");

    // Introduce error: Flip 1 bit in the first byte
    tx[0] ^= 0x01; 

    printf("\nData with ERROR: ");
    for ( i = 0; i < count + 2; i++)
        printf("%02X ", tx[i]);

    // Verification - After Error
    uint16_t verify_error = crc_ccitt(tx, count + 2);
    if (verify_error == 0)
        printf("\nCRC verification passed (unexpected)");
    else
        printf("\nCRC verification FAILED (ERROR DETECTED)");

    return 0;
}
