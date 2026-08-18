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
//  User Define Macros for error handling
//
///////////////////////////////////////////////////////////////////////////////////////////////////
#define ERR_INVALID_PARAMETER -1

#define ERR_NO_INODES -2

#define ERR_FILE_ALREADY_EXIST -3
#define ERR_FILE_NOT_EXIST -4

#define ERR_PERMISSION_DENIED -5

#define ERR_INSUFFICIENT_SPACE -6
#define ERR_INSUFFICIENT_DATA -7

#define ERR_MAX_FILES_OPEN -8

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


/////////////////////////////////////////////////////////////////////////////////////////////////
//
//  Function Name : isFileExist
//  Description   : It is used to check whether file is already exist or not
//  Input         : It accepts file name 
//  Output        : It returns the true
//  Author        : Anuja Santosh Dhanwate
//  Date          : 19/02/2026
//
///////////////////////////////////////////////////////////////////////////////////////////////////
bool isFileExist(
                   char *name //file name
                )
{
    PINODE temp = head;
    bool bFlag = false;

    while(temp !=  NULL)
    {
        if((strcmp(name,temp->FileName)==0) && (temp->FileType == REGULARFILE))
        {
            bFlag = true;
            break;
             
        }
        temp = temp->next;
    

    }

    return bFlag;
}


/////////////////////////////////////////////////////////////////////////////////////////////////
//
//  Function Name : CreateFile
//  Description   : It is used to create new regular file
//  Input         : It accepts file name and permissions
//  Output        : It returns the file descriptor
//  Author        : Anuja Santosh Dhanwate
//  Date          : 19/02/2026
//
///////////////////////////////////////////////////////////////////////////////////////////////////

int CreateFile(
                  char *name,        // Name of new File
                  int permission     // Permission for that file
              )
{
    PINODE temp = head;
    int i =0;

    printf("Total number of inodes remainning : %d\n",superobj.FreeInodes);

    // if name is missing
    if(name == NULL)
    {
        return ERR_INVALID_PARAMETER;

    }

    // if the permission value is wrong
    // permission->1 -> READ
    // permission->2 -> WRITE
    // permission->3 -> READ + WRITE
    if(permission < 1 || permission > 3)
    {
        return ERR_INVALID_PARAMETER;

    }
    
    // if the inodes are full
    if(superobj.FreeInodes ==0)
    {
        return ERR_NO_INODES;
    }

    // if file is already present
    if(isFileExist(name) == true)
    {
        return ERR_FILE_ALREADY_EXIST;

    }

    // search empty Inode
    while(temp != NULL)
    {
        if(temp->FileType ==0)
        {
            break;

        }
        temp = temp->next;

    }

    if(temp == NULL)
    {
        printf("There is no inodes\n");
        return ERR_NO_INODES;

    }

    // Search for empty UFDT entry
    //Note : 0,1,2 are reserved
    for(i = 3 ; i < MAXOPENFILES; i++)
    {
        if(uareaobj.UFDT[i]== NULL)
        {
            break;

        }
    }

    // UFDT is full
    if(i == MAXOPENFILES)
    {
        return ERR_MAX_FILES_OPEN;
    }

    // Allocate emomery for file table  // file table ready
    uareaobj.UFDT[i] = (PFILETABLE)malloc(sizeof(FILETABLE));      

    // Initialise file table
    uareaobj.UFDT[i]->ReadOffset =0;
    uareaobj.UFDT[i]->WriteOffset =0; 
    uareaobj.UFDT[i]->Mode = permission;

    // Connect file table with Inode
    uareaobj.UFDT[i]->ptrinode = temp;

    // initalise elements of Inode
    strcpy(uareaobj.UFDT[i]->ptrinode->FileName,name);

    uareaobj.UFDT[i]->ptrinode->FileSize = MAXFILESIZE;

    uareaobj.UFDT[i]->ptrinode->ActualFileSize = 0;

    uareaobj.UFDT[i]->ptrinode->FileType = REGULARFILE;

    uareaobj.UFDT[i]->ptrinode->ReferenceCount = 1;

    uareaobj.UFDT[i]->ptrinode->Permission = permission;

    // Allocate ememory for files data
    uareaobj.UFDT[i]->ptrinode->Buffer = (char *)malloc(MAXFILESIZE);

    superobj.FreeInodes--;

    return i;  //i - File descriptor
}

/////////////////////////////////////////////////////////////////////////////////////////////////
//
//  Function Name : LsFile()
//  Description   : It is used to list all files
//  Input         : Noting
//  Output        : Noting
//  Author        : Anuja Santosh Dhanwate
//  Date          : 19/02/2026
//
///////////////////////////////////////////////////////////////////////////////////////////////////
// ls -|
void LsFile()
{
    PINODE temp = head;

    printf("-----------------------------------------------------------\n");
    printf("-----------------Anuja CVFS Files Information--------------\n");
    printf("-----------------------------------------------------------\n");

    while(temp != NULL)
    {
        if(temp->FileType != 0)
        {
            printf("%d\t%s\t%d\n",temp->InodeNumber,temp->FileName,temp->ActualFileSize);
        }

         temp = temp->next;
    }

    printf("-------------------------------------------------------------\n");

}

/////////////////////////////////////////////////////////////////////////////////////////////////
//
//  Function Name : UnlinkFile()
//  Description   : It is used to delete the file
//  Input         : File Name
//  Output        : Noting
//  Author        : Anuja Santosh Dhanwate
//  Date          : 20/02/2026
//
///////////////////////////////////////////////////////////////////////////////////////////////////
int UnlinkFile(
                 char *name

              )
{
    int i =0;

    if(name == NULL)
    {
        return ERR_INVALID_PARAMETER;

    }

    if(isFileExist(name)== false)
    {
        return ERR_FILE_NOT_EXIST;

    }


    // Travel the UFDT
    for(i=0; i< MAXOPENFILES ; i++)
    {
        if(uareaobj.UFDT[i] != NULL)
        {
            if(strcmp(uareaobj.UFDT[i]->ptrinode->FileName,name)==0)
            {
                // Deallocate memory of Buffer
                free(uareaobj.UFDT[i]->ptrinode->Buffer);
                uareaobj.UFDT[i]->ptrinode->Buffer = NULL;

                // Reset all values of inode
                // Dont deallocate memory of inode
                uareaobj.UFDT[i]->ptrinode->FileSize = 0;

                uareaobj.UFDT[i]->ptrinode->ActualFileSize = 0;

                uareaobj.UFDT[i]->ptrinode->FileType =0;

                uareaobj.UFDT[i]->ptrinode->ReferenceCount =0;

                uareaobj.UFDT[i]->ptrinode->Permission = 0;

                memset(uareaobj.UFDT[i]->ptrinode->FileName,'\0',sizeof(uareaobj.UFDT[i]->ptrinode->FileName));

                // Deallocate memory for file table
                free(uareaobj.UFDT[i]);

                // set NULL to UFDT
                uareaobj.UFDT[i] = NULL;

                // increment free inodes count

                superobj.FreeInodes++;

                break;  // IMP
            
            }// End of if
        }// End of if
    }//End of for

    return EXECURE_SUCCESS;

}//End of Function


////////////////////////////////////////////////////////////////////////////////////////////////
//
//  Function Name : WriteFile()
//  Description   : It is used to write the data into the file
//  Input         : File Descriptor
//                  Address of Buffer which contains data
//                  Size of data that we want to write
//  Output        : Number of bytes syccessfully written
//  Author        : Anuja Santosh Dhanwate
//  Date          : 20/02/2026
//
///////////////////////////////////////////////////////////////////////////////////////////////////
int WriteFile(
                int fd,
                char *data,
                int Size
              )
{
    printf("File Descriptor : %d\n",fd);
    printf("Data that we want to write : %s\n",data);
    printf("Number of bytes that we want to write : %d\n",Size);

    // Invalid FD
    if(fd < 0 || fd > MAXOPENFILES)
    {
        return ERR_INVALID_PARAMETER;
    }

    //FD pints to NULL
    if(uareaobj.UFDT[fd]==NULL)
    {
        return ERR_FILE_NOT_EXIST;
    }

    // There is no permission to write
    if(uareaobj.UFDT[fd]->ptrinode->Permission < WRITE)
    {
        return ERR_PERMISSION_DENIED;
    }

    // Insufficient space
    if((MAXFILESIZE - uareaobj.UFDT[fd]->WriteOffset) < Size)
    {
        return ERR_INSUFFICIENT_SPACE;
    }

    // write the data into the file

    strncpy(uareaobj.UFDT[fd]->ptrinode->Buffer + uareaobj.UFDT[fd]->WriteOffset,data,Size);

    // update the write offset
    uareaobj.UFDT[fd]->WriteOffset = uareaobj.UFDT[fd]->WriteOffset + Size;

    // Update the actual file size
    uareaobj.UFDT[fd]->ptrinode->ActualFileSize =   uareaobj.UFDT[fd]->ptrinode->ActualFileSize + Size;


    return Size;


}

////////////////////////////////////////////////////////////////////////////////////////////////
//
//  Function Name : ReadFile()
//  Description   : It is used to read the data from the file
//  Input         : File Descriptor
//                  Address of empty Buffer
//                  Size of data that we want to read
//  Output        : Number of bytes syccessfully read
//  Author        : Anuja Santosh Dhanwate
//  Date          : 20/02/2026
//
///////////////////////////////////////////////////////////////////////////////////////////////////
int ReadFile(
               int fd,
               char *data,
               int Size

            )
{

    // Invalid FD
    if(fd < 0 || fd > MAXOPENFILES)
    {
        return ERR_INVALID_PARAMETER;
    }

    if(data == NULL)
    {
        return ERR_INVALID_PARAMETER;
    }

    if(Size <= 0)
    {
        return ERR_INVALID_PARAMETER;
    }

    if(uareaobj.UFDT[fd] == NULL)
    {
        return ERR_FILE_NOT_EXIST;
    }

    //Filter for permission
    if(uareaobj.UFDT[fd]->ptrinode->Permission < READ)
    {
        return ERR_PERMISSION_DENIED;
    }

    // insufficient data
    if((MAXFILESIZE - uareaobj.UFDT[fd]->ReadOffset) < Size)
    {
        return ERR_INSUFFICIENT_DATA;
    }

    // Read the data
    strncpy(data,uareaobj.UFDT[fd]->ptrinode->Buffer + uareaobj.UFDT[fd]->ReadOffset,Size);

    // Update the read offset
    uareaobj.UFDT[fd]->ReadOffset =   uareaobj.UFDT[fd]->ReadOffset + Size;

    return Size;

    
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
    char InputBuffer[MAXFILESIZE] = {'\0'};
    
    char *EmptyBuffer = NULL;

    int iCount = 0;
    int iRet =0;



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
        fgets(str,sizeof(str),stdin);   // work like scanf  str - kashat ghyaych , sizeof(str) - kiti ghyaych , stdin - kuthun ghyaych
        
        iCount = sscanf(str,"%s %s %s %s %s",Command[0],Command[1],Command[2],Command[3],Command[4]);

        fflush(stdin);

        if(iCount ==1)
        {
            // Anuja CVFS:> exit
            if(strcmp("exit",Command[0]) ==0)   // strcmp sttring compaire
            {
                printf("Thank you for using Anuja CVFS\n");
                printf("Deallocating all the allocated resources\n");

                break;
            }
            //Anuja CVFS:> ls
            else if(strcmp("ls",Command[0])==0)
            {
                LsFile();

            }
            //Anuja CVFS:> help
            else if(strcmp("help",Command[0])==0)
            {
                DisplayHelp();
            }
            //Anuja CVFS:> clear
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
            //Anuja CVFS:> man ls
            if(strcmp("man",Command[0])==0)
            {
                ManPageDisplay(Command[1]);

            }

            //Anuja CVFS:> unlink Demo.txt
            if(strcmp("unlink",Command[0])==0)
            {
                iRet = UnlinkFile(Command[1]);

                if(iRet == ERR_INVALID_PARAMETER)
                {
                    printf("Error : Invalid parameter\n");
                }

                if(iRet == ERR_FILE_NOT_EXIST)
                {
                    printf("Error : Unable to delete as there is no such file\n");
                }

                if(iRet == EXECURE_SUCCESS)
                {
                    printf("File gets successfully deleted\n");

                }

            }
            // Anuja CVFS :> write 2
            else if(strcmp("write",Command[0])==0)
            {
                printf("Enter the data that you want to write : \n");
                fgets(InputBuffer,MAXFILESIZE,stdin);

                iRet = WriteFile(atoi(Command[1]),InputBuffer,strlen(InputBuffer)-1);

                if(iRet == ERR_INVALID_PARAMETER)
                {
                    printf("Error : Invalid Parameters\n");
                }
                else if(iRet == ERR_FILE_NOT_EXIST)
                {
                    printf("Error : There is no such file\n");
                }
                else if(iRet == ERR_PERMISSION_DENIED)
                {
                    printf("Error : Unable to write as there is no permission\n");

                }
                else if(iRet == ERR_INSUFFICIENT_SPACE)
                {
                    printf("Error : Unable to write as there is no space\n");
                }
                else
                {
                    printf("%d bytes gets succesfully written\n",iRet);
                }
            }
            else
            {
                printf("There is no such command\n");
            }
        }// End of else if 2
        else if(iCount ==3)
        {
            //Anuja CVFS:> creat Ganesh.txt 3
           if(strcmp("creat",Command[0])==0)
            {
                iRet = CreateFile(Command[1],atoi(Command[2]));    // atoi assci to integer 
                
                if(iRet == ERR_INVALID_PARAMETER)
                {
                    printf("Error : Unable to create the file as parameters are invlid\n");
                    printf("Please refer man page\n");
                }

                if(iRet == ERR_NO_INODES)
                {
                    printf("Error : Unable to create file as there is no inode\n");

                }

                if(iRet == ERR_FILE_ALREADY_EXIST)
                {
                    printf("Error : Unable to create file because the file is alredy present\n");
                }

                if(iRet == ERR_MAX_FILES_OPEN)
                {
                    printf("Error : Unable to create file\n");
                    printf("Max opened files limit reached\n");
                }

                printf("File gets succesfully created with FD %d\n",iRet);

            }
            // Anuja CVFS : read 3 10
            else if(strcmp("read",Command[0])==0)
            {
                EmptyBuffer = (char*)malloc(sizeof(atoi(Command[2])));
                iRet = ReadFile(atoi(Command[1]), EmptyBuffer , atoi(Command[2]));

                if(iRet == ERR_INVALID_PARAMETER)
                {
                    printf("Error : Invalid Parameter\n");
                }
                else if(iRet == ERR_PERMISSION_DENIED)
                {
                    printf("Error : Permission denied\n");
                }
                else if(iRet == ERR_INSUFFICIENT_DATA)
                {
                    printf("Error : Insufficient data\n");

                }
                else
                {
                    printf("Read operation is succesfully\n");
                    printf("Data from file is : %s\n",EmptyBuffer);

                    free(EmptyBuffer);
                }
            }
            else
            {
                printf("There is no such command\n");
            }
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












