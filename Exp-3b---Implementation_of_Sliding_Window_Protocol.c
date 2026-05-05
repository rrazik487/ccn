#include <stdio.h>
#include <stdlib.h>
int main() {
int window_size, total_frames;
int base = 0, next_frame = 0;
int ack;
printf("Enter total number of frames: ");
scanf("%d", &total_frames);
printf("Enter window size: ");
scanf("%d", &window_size);
printf("\n--- Sliding Window Protocol (Go-Back-N) ---\n");
while (base < total_frames) {
/* Send frames within window */
while (next_frame < base + window_size && next_frame < total_frames) {
printf("Sender: Frame %d sent\n", next_frame);
next_frame++;
}
printf("\nEnter ACK received (-1 for timeout): ");
scanf("%d", &ack);
if (ack == -1) {
printf("Timeout! Resending frames from Frame %d\n\n", base);
next_frame = base; // Go back and resend
} else if (ack >= base) {
printf("ACK received for Frame %d\n\n", ack);
base = ack + 1; // Slide the window
} else {
printf("Duplicate ACK received\n\n");
}
}
printf("All frames transmitted successfully.\n");
return 0;
}
