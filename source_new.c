#include<stdio.h>
#include<stdlib.h>
#include<string.h>
int main(){
    FILE *fp,*fp_in,*fp_out,*fplace,*fwrite;
    fp = fopen("latlonfile.csv","r");
    if(!fp)         return -1;
    char str[5][1000];
    char copy[5][1000];
    char *p;
    char lat[5][15];
    char lon[5][15];
    char place[10000];
    char final_place[400];
    int i=0;
    int l=0;
    int len1,len2,len3,len4;
    while(i<5 && fgets(str[i],sizeof(str[i]),fp)){
        strcpy(copy[i],str[i]);
        p = strtok(copy[i],",");
        p = strtok(NULL,",");
        while(*p!='\0' && *p!='\n' && *p!='\r'){
            lat[i][l]=*p;
            l++;
            p++;
        }
        lat[i][l]='\0';
        l=0;

        p = strtok(NULL,",");
        while(*p!='\0' && *p!='\n' && *p!='\r'){
            if(*p==' '){
                p++;
            }
            lon[i][l]=*p;
            l++;
            p++;
        }
        lon[i][l]='\0';
        l=0;
        i++;
    }
    len1=strlen(str[1])-1;
    len2=strlen(str[2])-1;
    len3=strlen(str[3])-1;
    len4=strlen(str[4])-1;
    str[1][len1]='\0';
    str[2][len2]='\0';
    str[3][len3]='\0';
    str[4][len4]='\0';

    fwrite=fopen("68011054.csv","w");
    fprintf(fwrite,"%s",str[0]);
    fclose(fwrite);

    char url[1000] ;
    for (int line = 1 ; line< 5; line++)
    {
    sprintf(url,"curl -s \"https://nominatim.openstreetmap.org/reverse?format=json&lat=%s&lon=%s\" > data.txt",lat[line],lon[line]);
    printf("%s\n" , url);
    system(url);

    fp_in = fopen("data.txt","r");
    fp_out = fopen("place.txt","w");

    fgets(place,sizeof(place),fp_in);
    char *token;
    
    token=strtok(place,",");
    while (!( *(token+1)=='d' && *(token+2)=='i' )){
        printf("\n%s\n ",token);
        token = strtok(NULL,",");
        if(*(token+1)=='d' && *(token+2)=='i'){
            break;
        }   
    }
    token=strtok(token,":");
    token=strtok(NULL,"\"");

    fprintf(fp_out,"%s",token);
    fclose(fp_out);

    fplace=fopen("place.txt","r");

    fgets(final_place,sizeof(final_place),fplace);

    fwrite=fopen("68011054.csv","a");

    fprintf(fwrite,"%s",str[line]);
    if(line==2){
        fprintf(fwrite,",");
    }
    
    fprintf(fwrite,"%s",final_place);
    fprintf(fwrite,"\n");
    fwrite++;

    }
    fclose(fwrite);
    fclose(fplace);
    fclose(fp);
    fclose(fp_in);
    fclose(fp_out);
    
}