#include "Buffer/StaticBuffer.h"
#include "Cache/OpenRelTable.h"
#include "Disk_Class/Disk.h"
#include "FrontendInterface/FrontendInterface.h"
#include <iostream>
#include <cstring>

int main(int argc, char *argv[]) {
  /* Initialize the Run Copy of Disk */

  // StaticBuffer buffer;
  // OpenRelTable cache;

  Disk disk_run;

  // // #STAGE 1

  // unsigned char buffer[BLOCK_SIZE];
  // Disk::readBlock(buffer, 7000);
  // char message[] = "Hi";
  // memcpy(buffer+20, message,3);
  // Disk::writeBlock(buffer, 7000);

  // unsigned char buffer2[BLOCK_SIZE];
  // Disk::readBlock(buffer2, 7000);
  // char message2[3];
  // memcpy(message2,buffer2+20,3);
  // std::cout << "Message: " << message2 << std::endl;

  // // Stage 1 - exercise 1
  // for(int i = 0; i < 4; i++)
  // {
  //   unsigned char buffer3[BLOCK_SIZE];
  //   Disk::readBlock(buffer3, i);
  //   int n = 10; // change as required
  //   for(int j = 0; j < n; j++)
  //   {
  //     printf("Block %d : byte : %d = %d\n",i,j,(int)buffer3[j]);
  //   }
  // }

// // #STAGE 2 - exercise 1

//   RecBuffer relCatBuffer(RELCAT_BLOCK);

//   HeadInfo relCatHeader;
  
//   relCatBuffer.getHeader(&relCatHeader);
  

//   for(int i = 0; i < relCatHeader.numEntries; i++)
//   {
//     Attribute relCatRecord[RELCAT_NO_ATTRS];
    
//     relCatBuffer.getRecord(relCatRecord, i);
    
//     printf ("Relation %s\n", relCatRecord[RELCAT_REL_NAME_INDEX].sVal);

//     int currBlock = ATTRCAT_BLOCK;

//     do 
//     {
//       RecBuffer attrCatBuffer(currBlock);
//       HeadInfo attrCatHeader;
//       attrCatBuffer.getHeader(&attrCatHeader);

//       for(int j = 0; j < attrCatHeader.numEntries; j++)
//       {
//         Attribute attrCatRecord[ATTRCAT_NO_ATTRS];

//         attrCatBuffer.getRecord(attrCatRecord, j);

//         if(strcmp(attrCatRecord[ATTRCAT_REL_NAME_INDEX].sVal, relCatRecord[RELCAT_REL_NAME_INDEX].sVal) == 0)
//         {
//           const char *attrType = attrCatRecord[ATTRCAT_ATTR_TYPE_INDEX].nVal == NUMBER ? "NUMBER" : "STRING";

//           printf("  %s: %s\n", attrCatRecord[ATTRCAT_ATTR_NAME_INDEX].sVal, attrType);
//         }
//       }
//       // std::cout << std::endl;

//       currBlock = attrCatHeader.rblock;
    
//     } while(currBlock != -1);
//   }

// // #STAGE 2 - exercise 2

//   RecBuffer relCatBuffer(RELCAT_BLOCK);

//   HeadInfo relCatHeader;
  
//   relCatBuffer.getHeader(&relCatHeader);
  
  

//   for(int i = 0; i < relCatHeader.numEntries; i++)
//   {
//     Attribute relCatRecord[RELCAT_NO_ATTRS];
    
//     relCatBuffer.getRecord(relCatRecord, i);
    
//     char *currentRel = relCatRecord[RELCAT_REL_NAME_INDEX].sVal;

//     char targetRel[] = "Students";
//     char newAttr[] = "Class";
//     char targetAttr[] = "Batch";


//     printf ("Relation %s\n", relCatRecord[RELCAT_REL_NAME_INDEX].sVal);

//     int currBlock = ATTRCAT_BLOCK;

//     do 
//     {
//       RecBuffer attrCatBuffer(currBlock);
//       HeadInfo attrCatHeader;
//       attrCatBuffer.getHeader(&attrCatHeader);

//       for(int j = 0; j < attrCatHeader.numEntries; j++)
//       {
//         Attribute attrCatRecord[ATTRCAT_NO_ATTRS];

//         attrCatBuffer.getRecord(attrCatRecord, j);

//         char *currentAttr = attrCatRecord[ATTRCAT_ATTR_NAME_INDEX].sVal;
//         if(strcmp(targetRel, currentRel) == 0 && strcmp(targetAttr, currentAttr) == 0)
//         {
//           printf("\nfound it\n");
//           printf("Original: %s\n\n", targetAttr);
//           strcpy(attrCatRecord[ATTRCAT_ATTR_NAME_INDEX].sVal, newAttr);
//           attrCatBuffer.setRecord(attrCatRecord, j);
//         }

//         if(strcmp(attrCatRecord[ATTRCAT_REL_NAME_INDEX].sVal, relCatRecord[RELCAT_REL_NAME_INDEX].sVal) == 0)
//         {
//           const char *attrType = attrCatRecord[ATTRCAT_ATTR_TYPE_INDEX].nVal == NUMBER ? "NUMBER" : "STRING";

//           printf("  %s: %s\n", attrCatRecord[ATTRCAT_ATTR_NAME_INDEX].sVal, attrType);
//         }
//       }
//       // std::cout << std::endl;

//       currBlock = attrCatHeader.rblock;
    
//     } while(currBlock != -1);
//   }


// // #STAGE 3 - buffer layer

//   StaticBuffer buffer;
  
//   RecBuffer relCatBuffer(RELCAT_BLOCK);

//   HeadInfo relCatHeader;
  
//   relCatBuffer.getHeader(&relCatHeader);
  

//   for(int i = 0; i < relCatHeader.numEntries; i++)
//   {
//     Attribute relCatRecord[RELCAT_NO_ATTRS];
    
//     relCatBuffer.getRecord(relCatRecord, i);
    
//     printf ("Relation %s\n", relCatRecord[RELCAT_REL_NAME_INDEX].sVal);

//     int currBlock = ATTRCAT_BLOCK;

//     do 
//     {
//       RecBuffer attrCatBuffer(currBlock);
//       HeadInfo attrCatHeader;
//       attrCatBuffer.getHeader(&attrCatHeader);

//       for(int j = 0; j < attrCatHeader.numEntries; j++)
//       {
//         Attribute attrCatRecord[ATTRCAT_NO_ATTRS];

//         attrCatBuffer.getRecord(attrCatRecord, j);

//         if(strcmp(attrCatRecord[ATTRCAT_REL_NAME_INDEX].sVal, relCatRecord[RELCAT_REL_NAME_INDEX].sVal) == 0)
//         {
//           const char *attrType = attrCatRecord[ATTRCAT_ATTR_TYPE_INDEX].nVal == NUMBER ? "NUMBER" : "STRING";

//           printf("  %s: %s\n", attrCatRecord[ATTRCAT_ATTR_NAME_INDEX].sVal, attrType);
//         }
//       }
//       // std::cout << std::endl;

//       currBlock = attrCatHeader.rblock;
    
//     } while(currBlock != -1);
//   }

  // // Stage 3 - CacheLayer
  
  // StaticBuffer buffer;
  // OpenRelTable cache;

  // // int relCatSize = RELCAT_NO_ATTRS * ATTR_SIZE;
  // // int attrCatSize = ATTRCAT_NO_ATTRS * ATTR_SIZE;

  // RelCatEntry *relCatBuf = new RelCatEntry;
  // // printf("yalla1\n");
  
  // RelCacheTable::getRelCatEntry(RELCAT_RELID, relCatBuf);
  // // printf("sdfg\n");
  // printf("Relation: %s\n", relCatBuf->relName);
  // // printf("yalla1.5\n");
  // for(int j = 0; j < relCatBuf->numAttrs; j++)
  // {
  //   AttrCatEntry *relCatEntry = new AttrCatEntry;
  //   AttrCacheTable::getAttrCatEntry(RELCAT_RELID, j, relCatEntry);
  //   const char *attrType = relCatEntry->attrType == NUMBER ? "NUM" : "STR";
  //   printf(" %s: %s\n", relCatEntry->attrName, attrType);
  //   free(relCatEntry);
  // }
  // printf("\n");

  // RelCatEntry *attrCatBuf = new RelCatEntry;
  
  // RelCacheTable::getRelCatEntry(ATTRCAT_RELID, attrCatBuf);
  // printf("Relation: %s\n", attrCatBuf->relName);

  // // printf("yalla3\n");
  // for(int j = 0; j < attrCatBuf->numAttrs; j++)
  // {
  //   // printf("j: %d\n", j);
  //   AttrCatEntry *attrCatEntry = new AttrCatEntry;
  //   AttrCacheTable::getAttrCatEntry(ATTRCAT_RELID, j, attrCatEntry);
  //   const char *attrType = attrCatEntry->attrType == NUMBER ? "NUM" : "STR";
  //   printf(" %s: %s\n", attrCatEntry->attrName, attrType);
  //   free(attrCatEntry);
  // }


  // // stage 3 exercise 1 cache students
  // printf("\n");
  // int STUD_RELID = 2;
  // RelCatEntry *studCatBuf = new RelCatEntry;
  
  // RelCacheTable::getRelCatEntry(STUD_RELID, studCatBuf);
  // printf("Relation: %s\n", studCatBuf->relName);

  // // printf("yalla3\n");
  // for(int j = 0; j < studCatBuf->numAttrs; j++)
  // {
  //   // printf("j: %d\n", j);
  //   AttrCatEntry *attrCatEntry = new AttrCatEntry;
  //   AttrCacheTable::getAttrCatEntry(STUD_RELID, j, attrCatEntry);
  //   const char *attrType = attrCatEntry->attrType == NUMBER ? "NUM" : "STR";
  //   printf(" %s: %s\n", attrCatEntry->attrName, attrType);
  //   free(attrCatEntry);
  // }
  // free(relCatBuf);
  // free(attrCatBuf);
  // free(studCatBuf);


  
  // Stage 4 - search

  StaticBuffer buffer;
  OpenRelTable cache;

  return FrontendInterface::handleFrontend(argc, argv);
}