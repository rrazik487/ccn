#include <stdio.h>
#include <string.h>

int main() {
    char data[100], stuffed[200];
    int i, j = 0;

    printf("Enter the data string: ");
    scanf("%s", data);

    for (i = 0; i < strlen(data); i++) {
        if (data[i] == 'F' || data[i] == 'E') {
            stuffed[j++] = 'E';  // Escape character
        }
        stuffed[j++] = data[i];
    }

    stuffed[j] = '\0';

    printf("After Character Stuffing: F%sF\n", stuffed);

    return 0;
}
