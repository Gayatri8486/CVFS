//////////////////////////////////////////////////////////////////////////////////////////////////
//
//  Header File Inclusion
//
///////////////////////////////////////////////////////////////////////////////////////////////////

#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<stdbool.h>
#include<string.h>

//////////////////////////////////////////////////////////////////////////////////////////////////
//
//  User Define Macros
//
///////////////////////////////////////////////////////////////////////////////////////////////////

// Maximum file size that we allow in the project
#define MAXFILESIZE 50

// how many files we open at a time
#define MAXOPENFILES 20  

// Max files we create
#define MAXINODE 5

#define READ 1
#define WRITE 2
#define EXECUTE 4

#define START 0
#define CURRENT 1
#define END 2

#define EXECURE_SUCCESS 0

#define REGULARFILE 1
#define SPECIALFILE 2


//////////////////////////////////////////////////////////////////////////////////////////////////
//
//  User Define Structure
//
///////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////
//
//  Structure Name : BootBlock
//  Description    : Holds the information to boot the OS
//
///////////////////////////////////////////////////////////////////////////////////////////////////
struct BootBlock // is for booting process
{
    char information[100];
};

//////////////////////////////////////////////////////////////////////////////////////////////////
//
//  Structure Name : SuperBlock
//  Description    : Holds the information about file system
//
///////////////////////////////////////////////////////////////////////////////////////////////////
struct SuperBlock 
{
    int TotalInodes;  // MAXINODE
    int FreeInodes;  // MAXINODE
};

//////////////////////////////////////////////////////////////////////////////////////////////////
//
//  Structure Name : Inode
//  Description    : Holds the information about the file 
//
///////////////////////////////////////////////////////////////////////////////////////////////////

#pragma pack(1)
struct Inode
{
    char FileName[20];
    int InodeNumber;
    int FileSize;
    int ActualFileSize;
    int FileType;
    int ReferenceCount;
    int Permission;
    char *Buffer;        // points malloc data ...it is data block in our project
    struct Inode *next;
};

typedef struct Inode INODE;
typedef struct Inode * PINODE;
typedef struct Inode ** PPINODE;


//////////////////////////////////////////////////////////////////////////////////////////////////
//
//  Structure Name : FileTable
//  Description    : Holds the information about opened file
//
///////////////////////////////////////////////////////////////////////////////////////////////////
struct FileTable
{
    int ReadOffset;
    int WriteOffset;
    int Mode;
    PINODE ptrinode;

};
typedef FileTable FILETABLE;
typedef FILETABLE * PFILETABLE;


//////////////////////////////////////////////////////////////////////////////////////////////////
//
//  Structure Name : UAREA
//  Description    : Holds the information about process file
//
///////////////////////////////////////////////////////////////////////////////////////////////////

struct UAREA
{
    char ProcessName[20];
    PFILETABLE UFDT[MAXOPENFILES];
};


/////////////////////////////////////////////////////////////////////////////////////////////////
//
//  Global Variables or objects used in the project
//
///////////////////////////////////////////////////////////////////////////////////////////////////

BootBlock bootobj;
SuperBlock superobj;
UAREA uareaobj;

PINODE head = NULL;



/////////////////////////////////////////////////////////////////////////////////////////////////
//
// Function Name :  InitialiseUAREA
//  Description   : it is used to initialise UAREA members
//  Author        : Anuja Santosh Dhanwate
//  Date          : 17/02/2026
//
///////////////////////////////////////////////////////////////////////////////////////////////////

void InitialiseUAREA()
{
    strcpy(uareaobj.ProcessName,"Myexe");
    int i = 0;
    for(i = 0; i < MAXOPENFILES; i++)
    {
        uareaobj.UFDT[i] = NULL;
    }

    printf("Anuja CVFS : UAREA gets initialised succesfully\n");

}


/////////////////////////////////////////////////////////////////////////////////////////////////
//
//  Function Name : InitialiseSuperBlock
//  Description   : it is used to initialise super block members
//  Author        : Anuja Santosh Dhanwate
//  Date          : 17/02/2026
//
///////////////////////////////////////////////////////////////////////////////////////////////////

void InitialiseSuperBlock()
{
    superobj.TotalInodes = MAXINODE;
    superobj.FreeInodes = MAXINODE;

    printf("Anuja CVFS : Super block gets initialised successfully\n");


}


////////////////////////////////////////////////////////////////////////////////////////////////
//
//  Function Name : CreateDILB
//  Description   : it is used to create Linkedlist of inodes
//  Author        : Anuja Santosh Dhanwate
//  Date          : 17/02/2026
//
///////////////////////////////////////////////////////////////////////////////////////////////////

void CreateDILB()
{
    int i = 1;
    PINODE newn = NULL;
    PINODE temp = head;

    for(i = 1; i<= MAXINODE ; i++)
    {
        newn = (PINODE)malloc(sizeof(INODE));

        strcpy(newn->FileName,"\0");
        newn->InodeNumber = i;
        newn->FileSize = 0;
        newn->ActualFileSize = 0;
        newn->FileType =0;
        newn->ReferenceCount = 0;
        newn->Permission = 0;
        newn->Buffer = NULL;
        newn->next = NULL;

        if(temp == NULL)      // LL is empty
        {
            head = newn;
            temp = head;
        }
        else                 // LL contains atleast 1 node
        {
            temp->next = newn;
            temp = temp->next;

        }
    }

    printf("Anuja CVFS : DILB created succesfully\n");
}



////////////////////////////////////////////////////////////////////////////////////////////////
//
//  Function Name : StartAuxillaryDataInitilisation
//  Description   : it is used to call such function which are used to initialise auxillary data
//  Author        : Anuja Santosh Dhanwate
//  Date          : 17/02/2026
//
///////////////////////////////////////////////////////////////////////////////////////////////////

void StartAuxillaryDataInitilisation()
{
    strcpy(bootobj.information,"Booting proceess of Anuja CVFS is done");

    printf("%s\n",bootobj.information);

    InitialiseSuperBlock();

    CreateDILB();

    InitialiseUAREA();

    printf("Anuja CVFS : Auxillary data initialised successfilly\n");
}


////////////////////////////////////////////////////////////////////////////////////////////////
//
//  Function Name : DisplayHelp
//  Description   : it is used to display the help page
//  Author        : Anuja Santosh Dhanwate
//  Date          : 18/02/2026
//
///////////////////////////////////////////////////////////////////////////////////////////////////

void DisplayHelp()
{

    printf("-----------------------------------------------------------\n");
    printf("--------------------Anuja CVFS Help Page ------------------\n");
    printf("-----------------------------------------------------------\n");

    printf("man   : it is used to display manual page\n");
    printf("clear : it is used to clear the terminal\n");
    printf("creat : it is used to create new file\n");
    printf("write : it is used to write the data into file\n");
    printf("read  : it is used to read the data from the file\n");
    printf("stat  : it is used to display statistical information\n");
    printf("unlink: it is used to delete the file\n");
    printf("exit  : it is used to terminate Anuja CVFS\n");

    printf("-----------------------------------------------------------\n");

    
}

////////////////////////////////////////////////////////////////////////////////////////////////
//
//  Function Name : ManPageDisplay
//  Description   : it is used to display man page
//  Author        : Anuja Santosh Dhanwate
//  Date          : 18/02/2026
//
///////////////////////////////////////////////////////////////////////////////////////////////////

void ManPageDisplay(char Name[])
{
    if(strcmp("ls",Name)==0)
    {
        printf("About : it is used to list the names of all files\n");
        printf("Usage : ls\n");

    }
    else if(strcmp("man",Name)==0)
    {
        printf("About : it is used to display manual page\n");
        printf("Usage : man command_name\n");
        printf("command_name : it is the name of command\n");
    }
    else if(strcmp("exit",Name)==0)
    {
        printf("About : it is used to terminate the shell\n");
        printf("Usage : exit\n");
    }
    else if(strcmp("clear",Name)==0)
    {
        printf("About : it is used to clear the shell\n");
        printf("Usage : clear\n");
    }
    else
    {
        printf("No manual entry for %s\n",Name);
    }
}





//////////////////////////////////////////////////////////////////////////////////////////////////
//
//  Entry Point Function of the Project
//
///////////////////////////////////////////////////////////////////////////////////////////////////

int main()
{
    char str[80] = {'\0'};
    char Command[5][20] = {{'\0'}};
    int iCount = 0;


    StartAuxillaryDataInitilisation();


    printf("-----------------------------------------------------------\n");
    printf("--------------Anuja CVFS started successfully -------------\n");
    printf("-----------------------------------------------------------\n");

    //infinite Listening shell
    while(1)
    {
        fflush(stdin);

        strcpy(str,"");

        printf("\nAnuja CVFS:> ");
        fgets(str,sizeof(str),stdin);   // work like scanf  str - lashat ghyaych , sizeof(str) - kiti ghyaych , stdin - kuthun ghyaych
        
        iCount = sscanf(str,"%s %s %s %s %s",Command[0],Command[1],Command[2],Command[3],Command[4]);

        fflush(stdin);

        if(iCount ==1)
        {
            if(strcmp("exit",Command[0]) ==0)   // strcmp sttring compaire
            {
                printf("Thank you for using Anuja CVFS\n");
                printf("Deallocating all the allocated resources\n");

                break;
            }
            else if(strcmp("ls",Command[0])==0)
            {
                printf("Inside ls\n");

            }
            else if(strcmp("help",Command[0])==0)
            {
                DisplayHelp();
            }
            else if(strcmp("clear",Command[0])==0)
            {
                #ifdef _WIN32
                system("cls");
                #else
                system("clear");
                #endif


            }

        }//End of if 1
        else if(iCount ==2)
        {
            if(strcmp("man",Command[0])==0)
            {
                ManPageDisplay(Command[1]);

            }
           
            
        }// End of else if 2
        else if(iCount ==3)
        {

        }// End of else if 3
        else if(iCount==4)
        {

        }//End of else if 4
        else
        {
            printf("Command not found\n");
            printf("Please refer help option to get more information\n");



        }// End of else
    }// End of while



    



    return 0;
}//End of main












