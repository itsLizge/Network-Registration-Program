//Lizge Goktas 2690618
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct Registration{
    int regID;
    char name[20];
    char surname[20];
    char status[20];
    int year;
    char deviceMACAddress[20];
};
struct Registration* Load_RegistrationData(char *filename,int *recordsize){
    FILE *file;
    file= fopen(filename,"r");
    if(file==NULL){
        printf("failed to open the file.\n");
        exit(1);
    }
    int size=0;
    char line[200];
    struct Registration *registrationData=NULL;
    fgets(line,sizeof(line),file);//to skip header line
    while(fgets(line,sizeof(line),file)!=NULL){
        if(scanf(line,"%d %s %s %s %d %s",&registrationData->regID,registrationData->name,registrationData->surname,registrationData->status,&registrationData->year,registrationData->deviceMACAddress)==6){
            registrationData=realloc(registrationData,sizeof(struct Registration)*(size+1));//everytime it loads one more data to inside because size begins with zero
        *recordsize++;
        }
    }
    fclose(file);
    return registrationData;
}
void display_registrationData(struct Registration *data,int size){
    int i;
    FILE *file= fopen("Registration.txt","r");
    if(file==NULL){
        printf("failed to open the file.\n");
        exit(1);
    }
    printf("REGID\tNAME\tSURNAME\tYEAR\tDEVICEMACADDRESS\n");
    for(i=0;i<size;i++){
        printf("%d %s %s %s %d %s\n",&data[i].regID,data[i].name,data[i].surname,&data[i].year,data[i].deviceMACAddress);
    }
    fclose(file);
}
struct Registration* add_registration(struct Registration *data,int *recordsize){
    struct Registration new;
    printf("please enter the name: ");
    scanf(" %s",new.name);
    printf("please enter the surname: ");
    scanf(" %s",new.surname);
    int status=1;
    while(status){//if status is not one of these it asks again.
        printf("please enter the status: ");
        scanf(" %s",new.status);
        if(strcmp(new.status,"Approved") == 0 || strcmp(new.status,"Declined") == 0 || strcmp(new.status,"Blocked") == 0){
            status=1;
        }
        else {
            printf("enter a valid status!\n");
            status = 0;
        }
    }
    printf("please enter the year: ");
    scanf("%d",&new.year);
    int valid=1;
    while(valid){
        printf("please enter the mac address: ");
        scanf(" %s",new.deviceMACAddress);
        if(strlen(new.deviceMACAddress)!=17){//total length should be 17
            printf("this is not valid!\n");
            valid=0;
        }//after two numbers there should be colon
        else if((new.deviceMACAddress[2]!=':')&&(new.deviceMACAddress[5]!=':')&&(new.deviceMACAddress[8]!=':')&&(new.deviceMACAddress[11]!=':')&&(new.deviceMACAddress[14]!=':')){
            printf("this is not valid!\n");
            valid=0;
        }
    }
    if(*recordsize==0){
        new.regID=1;
    }else{
        new.regID=data->regID+1;//new regID will be one more than the previous one
    }

    struct Registration *newData=realloc(data, (*recordsize + 1) * sizeof(struct Registration *));
    if(newData==NULL){
        printf("Failed to allocate memory!");
        return data;
    }
    newData[*recordsize]=new;
    *recordsize++;
    printf("It is recorded successfully!\n");
    return newData;
}
void Sort(struct Registration *data,int size){
    int option;
    printf("Which column(1: year, 2:surname)?: ");
    scanf("%d",&option);
    while(option != 1 && option!= 2 ){
        printf("please enter 1(year) or 2(surname)!");
        scanf("%d",&option);
    }
    int swapped;//according to worksheet 14
    do{
        swapped=0;
        for(int i=1;i<size;i++){
            if(option==1){
                if(data[i].year>data[i+1].year) {
                    struct Registration temp=data[i];
                    data[i]=data[i+1];
                    data[i+1]=temp;
                    swapped=1;
                }
            }else if(option==2){
                if(strcmp(data[i].surname,data[i+1].surname)>0){
                    struct Registration temp=data[i];
                    data[i]=data[i+1];
                    data[i+1]=temp;
                    swapped=1;
                }
            }
        }
    }while(swapped);
}
void Statistics(struct Registration *data,int size){
    int approved=0;
    int declined=0;
    int blocked=0;
    for(int i=1;i<size;i++){//incrementing by one if it exists
        if(strcmp(data[i].status,"Approved")==0){
            approved++;
        }else if(strcmp(data[i].status,"Declined")==0){
            declined++;
        }else if(strcmp(data[i].status,"Blocked")==0){
            blocked++;
        }
    }
    printf("\n%d Blocked\n%d Approved\n%d Declined\n",blocked,approved,declined);
}


void menu(){
    printf("What would you like to do?\n"
           "1 - add\n"
           "2 - sort\n"
           "3 - statistics\n"
           "4 - exit\n");
}

int main(int argc,char *argv[]) {
    char filename[50];
    int recordsize=0;
    struct Registration *registrationData=NULL;

    if(argc<2){
        printf("enter file name: ");
        scanf(" %s",argv[0]);
        return 1;
    }
    FILE *file;
    file= fopen(filename,"r");
    while(strcmp(filename,"RegistrationData.txt")!=0){//zero if they are same
        printf("This file doesn't exist.Please enter again: ");
        scanf(" %s",filename);
        file= fopen(filename,"r");
    }
    fclose(file);
    registrationData= Load_RegistrationData(filename,&recordsize);
    printf("The registration records file (%s) has been successfully loaded!\n",filename);
    printf("The following records have been loaded:\n");
    display_registrationData(registrationData,recordsize);
    int exit=0;
    int choice;
    do{
        menu();
        scanf("%d",&choice);
        switch(choice){
            case 1:
                add_registration(registrationData,&recordsize);
                break;
            case 2:
                Sort(registrationData,recordsize);
                break;
            case 3:
                Statistics(registrationData,recordsize);
                break;
            case 4:
                exit=1;
                printf("Bye!!");
            default:
                printf("please enter a valid choice!\n");
        }
    } while (exit!=1);
    free(registrationData);
    return 0;
}
