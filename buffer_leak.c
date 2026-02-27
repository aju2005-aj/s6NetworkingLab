#include<stdio.h>
void main(){
	int bucket_size,output_rate,n;
	int packet_size[50];
	int i,remaining=0;
	printf("Enter the bucket size : ");
	scanf("%d",&bucket_size);
	printf("Enter the output rate : ");
	scanf("%d",&output_rate);
	printf("Enter the number of bucket : ");
	scanf("%d",&n);
	printf("Enter the packet size : \n");
	for(i=0;i<n;i++){
		scanf("%d",&packet_size[i]);
	}
	printf("\n packet\tpacket_size\tAccepted\tRemaining\n");
	for(i=0;i<n;i++){
		if (packet_size[i]<=(bucket_size-remaining))
		{
			remaining+=packet_size[i];
			printf("%d\t\t%d\t\tyes\t%d\n",i+1,packet_size[i],remaining);
		}else{

			printf("%d\t\t%d\t\tNo(Dropped)\t%d\n",i+1,packet_size[i],remaining);
		}if(remaining>=output_rate) remaining-=output_rate;
		else remaining=0;
	}
}
