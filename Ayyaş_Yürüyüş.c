#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<time.h>

//Stephen Jay Gould, Yaþamýn Tüm Çeþitliliði, Versus Yayýnevi syf. 196
//Ayyaþ Yürüyüþü Simülasyonu

int sort_ascending(int *array, int n){
	
		int i,j;
	
		for(i=1;i<n;i++){
		
		int temp = array[i];
		
		for(j=i; j>0 && temp<array[j-1];j--){
			
			array[j] = array[j-1];
		}
		array[j] = temp;
	}
	
}

int random_0_1(){
	return(rand()%2);
}

int main(){
	
	int i,j,counter,place=1,random,sum=0,counter_arr[1000],max_counter=0,mod=0,mod_max_counter=0,place_counter=0,distance=12;
	long min_counter=10000000,place_hist_arr[distance];
	double place_weighted_hist_arr[distance];
	double* place_weighted_arr;
	place_weighted_arr= (double*)malloc(300000*sizeof(double));
	long* place_arr;
	place_arr = (long*)malloc(300000*sizeof(long));
	double average;
	
	srand(time(NULL));
	
	for(i=0;i<1000;i++){
		
		counter = 0;
		place = 1;
		
		while(place!=distance){
			
			random = random_0_1();
			printf("%d, ",random);
			
			if(random==1)
				place++;
			else if(random==0&&place!=1)
				place--;
			
			place_arr[place_counter]=place;
			place_counter++;
			
			printf("%d\n",place);
		
			counter++;
		}
		

		
		counter_arr[i] = counter;
		printf("%d\n",counter);
		sum+=counter;
		printf("%d\n",sum);
	}
	
	for(i=0;i<1000;i++)
		for(j=0;j<=place_counter;j++)
			place_weighted_arr[j]=place_arr[j]*counter_arr[i]*exp(-counter_arr[i]/100); //bunu ne yapmalý?
			
	for(i=0;i<=place_counter;i++){
		
		printf("%lf, ", place_weighted_arr[i]);
	}
	
	
	printf("\n%d\n ",place_counter);
	
	for(i=0;i<=place_counter;i++){
		
		printf("%ld, ", place_arr[i]);
	}
	
	average = (double)sum/1000;
	printf("\n1000 seferde, (ortalama) sona ulasmak icin adim sayisi (duvara toslama dahil): %lf\n", average);
	
	for(i=0;i<1000;i++){
		if(counter_arr[i]>max_counter)
			max_counter = counter_arr[i];
		
		if(counter_arr[i]<min_counter)
			min_counter = counter_arr[i];
	}
	
	printf("En fazla adimla varilan seferdeki adim sayisi: %d\n", max_counter);
	printf("En az adimla varilan seferdeki adim sayisi: %d\n", min_counter);
	
	sort_ascending(counter_arr,1000);
	
		for(i=0;i<1000;i++){
		
			printf("%d, ", counter_arr[i]);
	}
	
	printf("\nMedyan: %d\n", counter_arr[500]);
	
	int mod_calc_arr[max_counter+1];
	for(i=0;i<max_counter+1;i++)
		mod_calc_arr[i]=0;
	
	for(i=0;i<1000;i++){

		for(j=min_counter;j<=max_counter;j++){
			if(counter_arr[i] == j){
				mod_calc_arr[j]++;
			}
		}
	}	
	
	printf("Her adim sayisindan kac sefer atildigi:\n ");
	for(i=0;i<max_counter+1;i++)
		printf("%d: %d, " , i, mod_calc_arr[i]); 
	
	for(i=0;i<max_counter+1;i++){
		if(mod_calc_arr[i]>mod_max_counter){
			mod_max_counter = mod_calc_arr[i];
			mod = i;
		}
	}
	printf("\nMod:%d: %d kere", mod, mod_max_counter);
	printf("\n\nSol duvarin varliginda tam anlamiyla yuzde elli rastgeleligin "); 			
	printf("yuksek aritmetik ortalama, daha kucuk medyan ve en kucuk mod yarattigina dikkat edin!!\n");
		
	for(i=1;i<=distance;i++){
		place_hist_arr[i-1]=0;
		for(j=0;j<=place_counter;j++){
			if(place_arr[j] == i)
				place_hist_arr[i-1]++;
		}
	}
	
	for(i=1;i<=distance;i++){
		printf("Kaç kere %d pozisyonunda bulunulmus: %ld\n",i,place_hist_arr[i-1]);
	}
	
	for(i=1;i<=distance;i++){
		place_weighted_hist_arr[i-1]=0;
		for(j=0;j<=place_counter;j++){
			if(place_arr[j] == i){
				place_weighted_hist_arr[i-1]+=place_weighted_arr[j];
			}
		}
	}
	
	for(i=1;i<=distance;i++){
		printf("Kaç kere %d pozisyonunda bulunulmus(agirlikli): %lf\n",i,place_weighted_hist_arr[i-1]);
	}
	
	return 0;
}
