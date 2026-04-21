#include <stdio.h>
#include<stdint.h>
#include<time.h>
#include <stdlib.h>
#include<math.h>
//補充
static uint8_t *pd;
static uint32_t siz,inow=0,st=0;
static char myname[21][40]={
    "Pad",
    "Subnet mask",
    "Time offset",
    "Router",
    "Time server",
    "Name server",
    "Domain name server",
    "Log server",
    "Cookie server",
    "LPR Server",
    "Impress server",
    "Resource location server",
    "Host name",
    "",
    "",
    "",
    "",
    "",
    "",
    "IP forwarding enable/disable",
    "Non-local source routing enable/disable"
};

int32_t dhcpParse( uint8_t *pData, uint32_t size ){
    if(pData!=NULL){
        // for(uint32_t i=0;i<size;i++){
            
        //     if(pData[i]>0&&pData[i]<12){
                
        //         if(i+6>=size||pData[i+1]!=4){
        //             return -1;
        //         }
        //         i+=5;
        //     }
        //     else if(pData[i]==12){
                
        //         if(i+2+pData[i+1]>=size||pData[i+1]<1){
        //             return -1;
        //         }
        //         i+=pData[i+1]+1;
        //     }
        //     else if(pData[i]==19||pData[i]==20){
                
        //         if(i+3>=size||pData[i+1]!=1||pData[i+2]>1){
        //             return -1;
        //         }
        //         i+=2;
        //     }
        //     else if(pData[i]==0||pData[i]==255){
                
        //         if(i+2>size||pData[i+1]!=0){
        //             return -1;
        //         }
        //         i++;
        //     }
        //     else{return -1;}
        // }
        pd=pData;siz=size;st=1;
        return 1;
    }//&&size==0ww
    else if(pData==NULL&&size==0){
        if(inow>=siz||st==0){st=0;return -1;}
        if(pd[inow]==2){
            if(inow+6>=siz||pd[inow+1]!=4){
                inow+=6;
                return -1;
            }
            int32_t sum=pd[inow+2]*16777216+pd[inow+3]*65536+pd[inow+4]*256+pd[inow+5];
            printf("Code: 2\nName: Time offset\nSize: 4\nData: %d\n"
            ,sum);
            inow+=6;
            return 1;
        }
        else if(pd[inow]>0&&pd[inow]<12){
            if(inow+6>=siz||pd[inow+1]!=4){
                inow+=6;
                return -1;
            }
            printf("Code: %hhu\nName: %s\nSize: 4\nData: %hhu.%hhu.%hhu.%hhu\n"
            ,pd[inow],myname[pd[inow]],pd[inow+2],pd[inow+3],pd[inow+4],pd[inow+5]);
            inow+=6;
            return 1;
        }
        else if(pd[inow]==12){
            if(inow+2+pd[inow+1]>=siz||pd[inow+1]<1){
                inow+=pd[inow+1]+2;
                return -1;
            }
            printf("Code: 12\nName: Host name\nSize: 4\nData: ");

            for(int32_t i=0;i<pd[inow+1];i++){
                printf("%c",pd[inow+i+2]);
            }
            printf("\n");
            inow+=pd[inow+1]+2;
            return 1;
        }
        else if(pd[inow]==19||pd[inow]==20){
            if(inow+3>=siz||pd[inow+1]!=1||pd[inow+2]>1){
                inow+=3;
                return -1;
            }
            printf("Code: %hhu\nName: %s\nSize: 1\nData: %hhu\n"
            ,pd[inow],myname[pd[inow]],pd[inow+2]);
            inow+=3;
            return 1;
        }
        else if(pd[inow]==0){
            printf("Code: 0\nName: Pad\nSize: 0\nData:\n");
            inow++;
            return 1;
        }
        else if(pd[inow]==255){
            printf("Code: 255\nName: End\nSize: 0\nData:\n");
            inow++;
            st=0;
            return 0;
        }
        else{return -1;}
    }
    else{return -1;}
    
}
