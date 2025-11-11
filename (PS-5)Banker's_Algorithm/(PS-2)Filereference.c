#include<stdio.h>

int main(){
    int n,m;
    FILE *fp = fopen("state.txt","r");
    if(!fp){
        printf("Error opening the File.\n");
        return 1;
    }

    fscanf(fp,"%d",&n);
    fscanf(fp,"%d",&m);

    int alloc[n][m],need[n][m],max[n][m];
    int finish[n],avail[m],safeSeq[n];

    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            fscanf(fp,"%d",&alloc[i][j]);
        }
    }
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            fscanf(fp,"%d",&max[i][j]);
        }
    }
    for(int i=0;i<m;i++){
        fscanf(fp,"%d",&avail[i]);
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
                    safeSeq[count++]=i;
                    finish[i]=1;
                    found=1;
                }
            }
        }
        if(found==0){
            printf("System is in UNSAFE STATE");
            return 0;
        }
    }
    printf("System is in SAFE STATE.\nSafe Sequence: \n");
    for(int i=0;i<n;i++){
        printf("P%d ",safeSeq[i]);
    }

    int reqP,request[m];
    printf("Enter process Nu,ner maling request(0 to %d): ",n-1);
    scanf("%d",&reqP);
    printf("Enter Resource Vector: ");
    for(int i=0;i<m;i++){
        scanf("%d",&request[i]);
    }

    for(int i=0;i<m;i++){
        if(request[i]>need[reqP][i]){
            printf("Error: Request exceeds process needs\n.");
        }
        if(request[i]>avail[i]){
            printf("Resources not available. Request cannot be granted.\n");
        }
    }

    for(int i=0;i<m;i++){
        avail[i]-=request[i];
        alloc[reqP][i]+=request[i];
        need[reqP][i]-=request[i];
    }
    for(int i=0;i<n;i++){
        finish[i]=0;
    }
    count=0;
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
                    safeSeq[count++]=i;
                    finish[i]=1;
                    found=1;
                }
            }
        }
        if(found==0){
            printf("System is in UNSAFE STATE due to request");
            return 0;
        }
    }
    printf("System is in SAFE STATE.\nSafe Sequence: \n");
    for(int i=0;i<n;i++){
        printf("P%d ",safeSeq[i]);
    }


    return 0;
}