#include <stdio.h>
#include <stdint.h>
uint16_t crc(uint8_t *d,int n){
uint16_t c=0xFFFF;
int i, j;
for( i=0;i<n;i++){
c^=d[i]<<8;
for( j=0;j<8;j++)
c=(c&0x8000)?(c<<1)^0x1021:c<<1;
}
return c;
}
int main(){
uint8_t d[]={0x59,0x38,0x56},tx[5];
int n=3;
uint16_t c=crc(d,n);
int i;
for( i=0;i<n;i++) tx[i]=d[i];
tx[n]=c>>8; tx[n+1]=c;
printf("CRC:%04X\nCheck:%s",
c, crc(tx,n+2)?"ERROR":"OK");
return 0;
}
