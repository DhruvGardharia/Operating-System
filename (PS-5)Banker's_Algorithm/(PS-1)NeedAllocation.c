#include<stdio.h>

int main(){
    int n,m;
    printf("Enter number of processes: \n");
    scanf("%d",&n);
    printf("Enter types of processes: \n");
    scanf("%d",&m);

    int alloc[n][m],need[n][m],max[n][m];
    int finish[n],avail[m],safeSeq[n];

    printf("Enter Allocation Matrix: \n");
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            scanf("%d",&alloc[i][j]);
        }
    }

    printf("Enter Max Matrix: \n");
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            scanf("%d",&max[i][j]);
        }
    }

    printf("Enter Available Resources: \n");
    for(int i=0;i<m;i++){
        scanf("%d",&avail[i]);
    }

    for(int i=0;i<n;i++){
        finish[i]=0;
    }

    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            need[i][j]=max[i][j]-alloc[i][j];
        }
    }

    int count=0;
    while(count<n){
        int found=0;
        for(int i=0;i<n;i++){
            if(finish[i]==0){
                int j;
                for(j=0;j<m;j++){
                    if(need[i][j]>avail[j]){
                        break;
                    }
                }
                if(j==m){
                    for(int k=0;k<m;k++){
                        avail[k]+=alloc[i][k];
                    }
                    finish[i]=1;
                    found=1;
                    safeSeq[count++]=i;
                }
            }
        }
        if(found==0){
            printf("The system is in UNSAFE STATE\n");
            return 0;
        }
    }
    printf("The system is in SAFE STATE.\nSafe Sequence: ");
    for(int i=0;i<n;i++){
        printf("P%d ",safeSeq[i]);
    }
    return 0;
}