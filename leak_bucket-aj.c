#include<stdio.h>
int main(){
int no_packet,bucket_size,rate,rem=0;
printf("Enter the bucket size : ");
scanf("%d",&bucket_size);
printf("Enter the output rate : ");
scanf("%d",&rate);
printf("Enter the number of packet : ");
scanf("%d",&no_packet);
int packet[no_packet];
printf("Enter the packet size : ");
for(int i=0;i<no_packet;i++){
	scanf("%d",&packet[i]);
	
}

printf("packet\tpacket_size\tAccepted\tRemaining\n");
for(int i=0;i<no_packet;i++){
	printf("%d\t",i+1);
	printf("%d\t",packet[i]);
	rem=rem+packet[i];
	if(rem<=10){
		printf("\tyes\t");
		rem=rem-4;
		printf("\t%d\n",rem);	
	}else{
		printf("\tNo(Dropped)\n");
		rem=rem-packet[i];
		continue;
	}
	
}

return 0;
}