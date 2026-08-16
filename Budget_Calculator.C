#include <stdio.h>
int main(){
    double revenue,expenses,surplus,deficit;
printf("\nEnter revenue:");
scanf("%lf", &revenue);
printf("\nEnter expenses" );
scanf("%lf", &expenses);
surplus = revenue - expenses;
deficit = expenses - revenue;
if(surplus > 0){
    printf("\nSurplus: %.2lf", surplus);
}
else{
    printf("\nDeficit: %.2lf", deficit);
}
return 0;
} 