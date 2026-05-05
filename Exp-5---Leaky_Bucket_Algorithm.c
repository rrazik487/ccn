#include <stdio.h>
#include <stdlib.h>
int main() {
int bucket_size, output_rate, n, i;
int packet_size;
printf("Enter the bucket size: ");
scanf("%d", &bucket_size);
printf("Enter the output rate: ");
scanf("%d", &output_rate);
printf("Enter the number of packets: ");
scanf("%d", &n);
int bucket_content = 0;
for(i = 1; i <= n; i++) {
printf("\nEnter the size of packet %d: ", i);
scanf("%d", &packet_size);
// Check overflow
if(bucket_content + packet_size > bucket_size) {
printf("Packet %d dropped (Overflow)\n", i);
} else {
bucket_content += packet_size;
printf("Packet %d added, Bucket content = %d\n", i, bucket_content);
}
// Leak packets based on output rate
if(bucket_content > 0) {
if(bucket_content <= output_rate)
bucket_content = 0;
else
bucket_content -= output_rate;
}
printf("After leaking, Bucket content = %d\n", bucket_content);
}
return 0;
}
