#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#define TIMEOUT 5
typedef struct {
int seq_num;
char data[20];
} Packet;
bool simulate_network_layer(void) {
// Simulate packet loss or corruption
return (rand() % 10 < 8); // 80% chance of successful transmission
}
void sender(void) {
int i;
Packet packet;
int seq_num = 0;
while (1) {// Create and send packet
packet.seq_num = seq_num;
sprintf(packet.data, "Data %d", seq_num);
printf("Sender: Sending packet %d\n", seq_num);
time_t start_time = time(NULL);
bool ack_received = false;
while (!ack_received) {
if (simulate_network_layer()) {
// Simulate sending packet
printf("Sender: Packet %d sent successfully\n", seq_num);
// Wait for ACK
if (simulate_network_layer()) {
printf("Sender: ACK received for packet %d\n", seq_num);
ack_received = true;
} else {
printf("Sender: ACK lost\n");
}
} else {
printf("Sender: Packet %d lost\n", seq_num);
}
// Check for timeout
if (time(NULL) - start_time > TIMEOUT) {
printf("Sender: Timeout, resending packet %d\n", seq_num);
start_time = time(NULL);
}
// Simulate some delay
for (i = 0; i < 100000000; i++);
}
seq_num = 1 - seq_num; // Toggle between 0 and 1
}
}
int main() {
srand(time(NULL));
sender();
return 0;
}
