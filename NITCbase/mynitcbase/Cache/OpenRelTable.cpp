#include "OpenRelTable.h"
#include <cstring>
#include <stdlib.h>
#include <iostream> //for verification


// // Stage 3 - only read

// OpenRelTable::OpenRelTable()
// {
//     // printf("caching started\n");
//     for(int i = 0; i< MAX_OPEN; i++)
//     {
//         RelCacheTable::relCache[i] = nullptr;
//         AttrCacheTable::attrCache[i] = nullptr;
//     }
//     /**** setting up Relation Catalog relation in the Relation Cache Table****/
//     RecBuffer relCatBlock(RELCAT_BLOCK);

//     Attribute relCatRecord[RELCAT_NO_ATTRS];
//     relCatBlock.getRecord(relCatRecord, RELCAT_SLOTNUM_FOR_RELCAT);

//     struct RelCacheEntry relCacheEntry;
//     RelCacheTable::recordToRelCatEntry(relCatRecord, &relCacheEntry.relCatEntry);
//     relCacheEntry.recId.block = RELCAT_BLOCK;
//     relCacheEntry.recId.slot = RELCAT_SLOTNUM_FOR_RELCAT;

//     RelCacheTable::relCache[RELCAT_RELID] = (struct RelCacheEntry*)malloc(sizeof(RelCacheEntry));
//     *(RelCacheTable::relCache[RELCAT_RELID]) = relCacheEntry;


//     /**** setting up Attribute Catalog relation in the Relation Cache Table ****/
//     RecBuffer attrCatBlock(RELCAT_BLOCK);

//     Attribute attrCatRecord[ATTRCAT_NO_ATTRS];
//     attrCatBlock.getRecord(attrCatRecord, RELCAT_SLOTNUM_FOR_ATTRCAT);
//     // printf("yalla0.5: attrCatrecord: %s\n", attrCatRecord[RELCAT_REL_NAME_INDEX].sVal);
//     struct RelCacheEntry attrCacheEntry;
//     RelCacheTable::recordToRelCatEntry(attrCatRecord, &attrCacheEntry.relCatEntry);
//     attrCacheEntry.recId.block = ATTRCAT_BLOCK;
//     attrCacheEntry.recId.slot = RELCAT_SLOTNUM_FOR_ATTRCAT;

//     RelCacheTable::relCache[ATTRCAT_RELID] = (struct RelCacheEntry*)malloc(sizeof(RelCacheEntry));
//     *(RelCacheTable::relCache[ATTRCAT_RELID]) = attrCacheEntry;
//     // printf("yalla1: attrechaceentry: %s\n", attrCacheEntry.relCatEntry.relName);
//   /************ Setting up Attribute cache entries ************/
//   // (we need to populate attribute cache with entries for the relation catalog
//   //  and attribute catalog.)
//     RecBuffer attrAttrCatBlock(ATTRCAT_BLOCK);
//   /**** setting up Relation Catalog relation in the Attribute Cache Table ****/
//     struct AttrCacheEntry *relCacheHead = nullptr;
//     struct AttrCacheEntry *prev = nullptr;
//     for(int i = 0; i < ATTRCAT_NO_ATTRS; i++)
//     {
//         Attribute attrRecord[ATTRCAT_NO_ATTRS];
//         attrAttrCatBlock.getRecord(attrRecord, i);

//         struct AttrCacheEntry *attrCacheattr = (struct AttrCacheEntry*) malloc(sizeof(AttrCacheEntry));
//         AttrCacheTable::recordToAttrCatEntry(attrRecord, &attrCacheattr->attrCatEntry);

//         attrCacheattr->recId.block = ATTRCAT_BLOCK;
//         attrCacheattr->recId.slot = i;

//         attrCacheattr->next = nullptr;

//         if(i == 0)
//         {
//             relCacheHead = attrCacheattr;
//         }
//         else
//         {
//             prev->next = attrCacheattr;
//         }

//         prev = attrCacheattr;
//         // attrCacheattr = attrCacheattr->next;
//         // prev->next = attrCacheattr;
//     }

//     AttrCacheTable::attrCache[RELCAT_RELID] = relCacheHead;

//     // printf("yalla2\n");
//     /**** setting up Attribute Catalog relation in the Attribute Cache Table ****/
//     struct AttrCacheEntry *attrCacheHead = nullptr;
//     prev = nullptr;
//     for(int i = RELCAT_NO_ATTRS; i < RELCAT_NO_ATTRS+ATTRCAT_NO_ATTRS; i++)
//     {
//         Attribute attrRecord[ATTRCAT_NO_ATTRS];
//         attrAttrCatBlock.getRecord(attrRecord,i);
//         // printf("attrrecord (openreltable): %s\n", attrRecord[ATTRCAT_REL_NAME_INDEX].sVal);

//         struct AttrCacheEntry *attrCacheattr = (struct AttrCacheEntry*) malloc(sizeof(AttrCacheEntry));
//         AttrCacheTable::recordToAttrCatEntry(attrRecord, &attrCacheattr->attrCatEntry);

//         attrCacheattr->recId.block = ATTRCAT_BLOCK;
//         attrCacheattr->recId.slot = i;
//         attrCacheattr->next = nullptr;
//         if(i == RELCAT_NO_ATTRS)
//         {
//             attrCacheHead = attrCacheattr;
//         }
//         else
//         {
//             prev->next = attrCacheattr;
//         }

//         prev = attrCacheattr;
//         // attrCacheattr = attrCacheattr->next;
//         // prev->next = attrCacheattr;
//     }
//     // printf("yalla3\n");

//     AttrCacheTable::attrCache[ATTRCAT_RELID] = attrCacheHead;
//     // if(attrCacheHead)
//     // {
//     //     printf("attrchachehead is not null: attrCacheHead: %s\n", attrCacheHead->attrCatEntry.relName);
//     // }
//     // printf("caching of relcat and attrcat done\n");
// }

// OpenRelTable::~OpenRelTable()
// {
//     for(int i = 0; i < MAX_OPEN; i++) {
//         if(RelCacheTable::relCache[i] != nullptr) {
//             free(RelCacheTable::relCache[i]);
//             RelCacheTable::relCache[i] = nullptr;
//         }
//     }
    
//     for(int i = 0; i < MAX_OPEN; i++) {
//         struct AttrCacheEntry* entry = AttrCacheTable::attrCache[i];
//         while(entry != nullptr) {
//             struct AttrCacheEntry* temp = entry;
//             entry = entry->next;
//             free(temp);
//         }
//         AttrCacheTable::attrCache[i] = nullptr;
//     }
//     // printf("relcat and atrrcat removed from cache\n");
// }

// //stage 3 - exercise 1

// OpenRelTable::OpenRelTable()
// {
//     int STUD_RELID = 2;

    
//     // printf("caching started\n");
//     for(int i = 0; i< MAX_OPEN; i++)
//     {
//         RelCacheTable::relCache[i] = nullptr;
//         AttrCacheTable::attrCache[i] = nullptr;
//     }
//     /**** setting up Relation Catalog relation in the Relation Cache Table****/
//     RecBuffer relCatBlock(RELCAT_BLOCK);

//     Attribute relCatRecord[RELCAT_NO_ATTRS];
//     relCatBlock.getRecord(relCatRecord, RELCAT_SLOTNUM_FOR_RELCAT);

//     struct RelCacheEntry relCacheEntry;
//     RelCacheTable::recordToRelCatEntry(relCatRecord, &relCacheEntry.relCatEntry);
//     relCacheEntry.recId.block = RELCAT_BLOCK;
//     relCacheEntry.recId.slot = RELCAT_SLOTNUM_FOR_RELCAT;

//     RelCacheTable::relCache[RELCAT_RELID] = (struct RelCacheEntry*)malloc(sizeof(RelCacheEntry));
//     *(RelCacheTable::relCache[RELCAT_RELID]) = relCacheEntry;


//     /**** setting up Attribute Catalog relation in the Relation Cache Table ****/
//     RecBuffer attrCatBlock(RELCAT_BLOCK);

//     Attribute attrCatRecord[ATTRCAT_NO_ATTRS];
//     attrCatBlock.getRecord(attrCatRecord, RELCAT_SLOTNUM_FOR_ATTRCAT);
//     // printf("yalla0.5: attrCatrecord: %s\n", attrCatRecord[RELCAT_REL_NAME_INDEX].sVal);
//     struct RelCacheEntry attrCacheEntry;
//     RelCacheTable::recordToRelCatEntry(attrCatRecord, &attrCacheEntry.relCatEntry);
//     attrCacheEntry.recId.block = RELCAT_BLOCK;
//     attrCacheEntry.recId.slot = RELCAT_SLOTNUM_FOR_ATTRCAT;

//     RelCacheTable::relCache[ATTRCAT_RELID] = (struct RelCacheEntry*)malloc(sizeof(RelCacheEntry));
//     *(RelCacheTable::relCache[ATTRCAT_RELID]) = attrCacheEntry;
//     // printf("yalla1: attrechaceentry: %s\n", attrCacheEntry.relCatEntry.relName);
//   /************ Setting up Attribute cache entries ************/
//   // (we need to populate attribute cache with entries for the relation catalog
//   //  and attribute catalog.)
//     RecBuffer attrAttrCatBlock(ATTRCAT_BLOCK);
//   /**** setting up Relation Catalog relation in the Attribute Cache Table ****/
//     struct AttrCacheEntry *relCacheHead = nullptr;
//     struct AttrCacheEntry *prev = nullptr;
//     for(int i = 0; i < ATTRCAT_NO_ATTRS; i++)
//     {
//         Attribute attrRecord[ATTRCAT_NO_ATTRS];
//         attrAttrCatBlock.getRecord(attrRecord, i);

//         struct AttrCacheEntry *attrCacheattr = (struct AttrCacheEntry*) malloc(sizeof(AttrCacheEntry));
//         AttrCacheTable::recordToAttrCatEntry(attrRecord, &attrCacheattr->attrCatEntry);

//         attrCacheattr->recId.block = ATTRCAT_BLOCK;
//         attrCacheattr->recId.slot = i;

//         attrCacheattr->next = nullptr;

//         if(i == 0)
//         {
//             relCacheHead = attrCacheattr;
//         }
//         else
//         {
//             prev->next = attrCacheattr;
//         }

//         prev = attrCacheattr;
//         // attrCacheattr = attrCacheattr->next;
//         // prev->next = attrCacheattr;
//     }

//     AttrCacheTable::attrCache[RELCAT_RELID] = relCacheHead;

//     // printf("yalla2\n");
//     /**** setting up Attribute Catalog relation in the Attribute Cache Table ****/
//     struct AttrCacheEntry *attrCacheHead = nullptr;
//     prev = nullptr;
//     for(int i = RELCAT_NO_ATTRS; i < RELCAT_NO_ATTRS+ATTRCAT_NO_ATTRS; i++)
//     {
//         Attribute attrRecord[ATTRCAT_NO_ATTRS];
//         attrAttrCatBlock.getRecord(attrRecord,i);
//         // printf("attrrecord (openreltable): %s\n", attrRecord[ATTRCAT_REL_NAME_INDEX].sVal);

//         struct AttrCacheEntry *attrCacheattr = (struct AttrCacheEntry*) malloc(sizeof(AttrCacheEntry));
//         AttrCacheTable::recordToAttrCatEntry(attrRecord, &attrCacheattr->attrCatEntry);

//         attrCacheattr->recId.block = ATTRCAT_BLOCK;
//         attrCacheattr->recId.slot = i;
//         attrCacheattr->next = nullptr;
//         if(i == RELCAT_NO_ATTRS)
//         {
//             attrCacheHead = attrCacheattr;
//         }
//         else
//         {
//             prev->next = attrCacheattr;
//         }

//         prev = attrCacheattr;
//         // attrCacheattr = attrCacheattr->next;
//         // prev->next = attrCacheattr;
//     }
//     // printf("yalla3\n");

//     AttrCacheTable::attrCache[ATTRCAT_RELID] = attrCacheHead;
    

//     // Studnet Relation into RelCache Stage exercise 1

//     RecBuffer studCatBlock(RELCAT_BLOCK);

//     Attribute studCatRecord[RELCAT_NO_ATTRS];
//     studCatBlock.getRecord(studCatRecord, STUD_RELID);

//     struct RelCacheEntry studCacheEntry;
//     RelCacheTable::recordToRelCatEntry(studCatRecord, &studCacheEntry.relCatEntry);
//     studCacheEntry.recId.block = RELCAT_BLOCK;
//     studCacheEntry.recId.slot = STUD_RELID;

//     RelCacheTable::relCache[STUD_RELID] = (struct RelCacheEntry*)malloc(sizeof(RelCacheEntry));
//     *(RelCacheTable::relCache[STUD_RELID]) = studCacheEntry;

//     // Studnet Relation into AttrCache exercise 1

//     struct AttrCacheEntry *studCacheHead = nullptr;
//     prev = nullptr;
//     for(int i = RELCAT_NO_ATTRS+ATTRCAT_NO_ATTRS; i < RELCAT_NO_ATTRS+ATTRCAT_NO_ATTRS+studCacheEntry.relCatEntry.numAttrs; i++)
//     {
//         Attribute attrRecord[ATTRCAT_NO_ATTRS];
//         attrAttrCatBlock.getRecord(attrRecord,i);
//         // printf("attrrecord (openreltable): %s\n", attrRecord[ATTRCAT_REL_NAME_INDEX].sVal);

//         struct AttrCacheEntry *attrCacheattr = (struct AttrCacheEntry*) malloc(sizeof(AttrCacheEntry));
//         AttrCacheTable::recordToAttrCatEntry(attrRecord, &attrCacheattr->attrCatEntry);

//         attrCacheattr->recId.block = ATTRCAT_BLOCK;
//         attrCacheattr->recId.slot = i;
//         attrCacheattr->next = nullptr;
//         if(i == RELCAT_NO_ATTRS+ATTRCAT_NO_ATTRS)
//         {
//             studCacheHead = attrCacheattr;
//         }
//         else
//         {
//             prev->next = attrCacheattr;
//         }

//         prev = attrCacheattr;
//         // attrCacheattr = attrCacheattr->next;
//         // prev->next = attrCacheattr;
//     }
//     // printf("yalla3\n");

//     AttrCacheTable::attrCache[STUD_RELID] = studCacheHead;
// }

// OpenRelTable::~OpenRelTable()
// {
//     for(int i = 0; i < MAX_OPEN; i++) {
//         if(RelCacheTable::relCache[i] != nullptr) {
//             free(RelCacheTable::relCache[i]);
//             RelCacheTable::relCache[i] = nullptr;
//         }
//     }
    
//     for(int i = 0; i < MAX_OPEN; i++) {
//         struct AttrCacheEntry* entry = AttrCacheTable::attrCache[i];
//         while(entry != nullptr) {
//             struct AttrCacheEntry* temp = entry;
//             entry = entry->next;
//             free(temp);
//         }
//         AttrCacheTable::attrCache[i] = nullptr;
//     }
//     // printf("relcat and atrrcat removed from cache\n");
// }


// // Stage 4

// OpenRelTable::OpenRelTable()
// {
//     int STUD_RELID = 2;

    
//     // printf("caching started\n");
//     for(int i = 0; i< MAX_OPEN; i++)
//     {
//         RelCacheTable::relCache[i] = nullptr;
//         AttrCacheTable::attrCache[i] = nullptr;
//     }
//     /**** setting up Relation Catalog relation in the Relation Cache Table****/
//     RecBuffer relCatBlock(RELCAT_BLOCK);

//     Attribute relCatRecord[RELCAT_NO_ATTRS];
//     relCatBlock.getRecord(relCatRecord, RELCAT_SLOTNUM_FOR_RELCAT);

//     struct RelCacheEntry relCacheEntry;
//     RelCacheTable::recordToRelCatEntry(relCatRecord, &relCacheEntry.relCatEntry);
//     relCacheEntry.recId.block = RELCAT_BLOCK;
//     relCacheEntry.recId.slot = RELCAT_SLOTNUM_FOR_RELCAT;

//     RelCacheTable::relCache[RELCAT_RELID] = (struct RelCacheEntry*)malloc(sizeof(RelCacheEntry));
//     *(RelCacheTable::relCache[RELCAT_RELID]) = relCacheEntry;


//     /**** setting up Attribute Catalog relation in the Relation Cache Table ****/
//     RecBuffer attrCatBlock(RELCAT_BLOCK);

//     Attribute attrCatRecord[ATTRCAT_NO_ATTRS];
//     attrCatBlock.getRecord(attrCatRecord, RELCAT_SLOTNUM_FOR_ATTRCAT);
//     // printf("yalla0.5: attrCatrecord: %s\n", attrCatRecord[RELCAT_REL_NAME_INDEX].sVal);
//     struct RelCacheEntry attrCacheEntry;
//     RelCacheTable::recordToRelCatEntry(attrCatRecord, &attrCacheEntry.relCatEntry);
//     attrCacheEntry.recId.block = RELCAT_BLOCK;
//     attrCacheEntry.recId.slot = RELCAT_SLOTNUM_FOR_ATTRCAT;

//     RelCacheTable::relCache[ATTRCAT_RELID] = (struct RelCacheEntry*)malloc(sizeof(RelCacheEntry));
//     *(RelCacheTable::relCache[ATTRCAT_RELID]) = attrCacheEntry;
//     // printf("yalla1: attrechaceentry: %s\n", attrCacheEntry.relCatEntry.relName);
//   /************ Setting up Attribute cache entries ************/
//   // (we need to populate attribute cache with entries for the relation catalog
//   //  and attribute catalog.)
//     RecBuffer attrAttrCatBlock(ATTRCAT_BLOCK);
//   /**** setting up Relation Catalog relation in the Attribute Cache Table ****/
//     struct AttrCacheEntry *relCacheHead = nullptr;
//     struct AttrCacheEntry *prev = nullptr;
//     for(int i = 0; i < ATTRCAT_NO_ATTRS; i++)
//     {
//         Attribute attrRecord[ATTRCAT_NO_ATTRS];
//         attrAttrCatBlock.getRecord(attrRecord, i);

//         struct AttrCacheEntry *attrCacheattr = (struct AttrCacheEntry*) malloc(sizeof(AttrCacheEntry));
//         AttrCacheTable::recordToAttrCatEntry(attrRecord, &attrCacheattr->attrCatEntry);

//         attrCacheattr->recId.block = ATTRCAT_BLOCK;
//         attrCacheattr->recId.slot = i;

//         attrCacheattr->next = nullptr;

//         if(i == 0)
//         {
//             relCacheHead = attrCacheattr;
//         }
//         else
//         {
//             prev->next = attrCacheattr;
//         }

//         prev = attrCacheattr;
//         // attrCacheattr = attrCacheattr->next;
//         // prev->next = attrCacheattr;
//     }

//     AttrCacheTable::attrCache[RELCAT_RELID] = relCacheHead;

//     // printf("yalla2\n");
//     /**** setting up Attribute Catalog relation in the Attribute Cache Table ****/
//     struct AttrCacheEntry *attrCacheHead = nullptr;
//     prev = nullptr;
//     for(int i = RELCAT_NO_ATTRS; i < RELCAT_NO_ATTRS+ATTRCAT_NO_ATTRS; i++)
//     {
//         Attribute attrRecord[ATTRCAT_NO_ATTRS];
//         attrAttrCatBlock.getRecord(attrRecord,i);
//         // printf("attrrecord (openreltable): %s\n", attrRecord[ATTRCAT_REL_NAME_INDEX].sVal);

//         struct AttrCacheEntry *attrCacheattr = (struct AttrCacheEntry*) malloc(sizeof(AttrCacheEntry));
//         AttrCacheTable::recordToAttrCatEntry(attrRecord, &attrCacheattr->attrCatEntry);

//         attrCacheattr->recId.block = ATTRCAT_BLOCK;
//         attrCacheattr->recId.slot = i;
//         attrCacheattr->next = nullptr;
//         if(i == RELCAT_NO_ATTRS)
//         {
//             attrCacheHead = attrCacheattr;
//         }
//         else
//         {
//             prev->next = attrCacheattr;
//         }

//         prev = attrCacheattr;
//         // attrCacheattr = attrCacheattr->next;
//         // prev->next = attrCacheattr;
//     }
//     // printf("yalla3\n");

//     AttrCacheTable::attrCache[ATTRCAT_RELID] = attrCacheHead;
    

//     // Student Relation into RelCache Stage exercise 1

//     RecBuffer studCatBlock(RELCAT_BLOCK);

//     Attribute studCatRecord[RELCAT_NO_ATTRS];
//     studCatBlock.getRecord(studCatRecord, STUD_RELID);

//     struct RelCacheEntry studCacheEntry;
//     RelCacheTable::recordToRelCatEntry(studCatRecord, &studCacheEntry.relCatEntry);
//     studCacheEntry.recId.block = RELCAT_BLOCK;
//     studCacheEntry.recId.slot = STUD_RELID;

//     RelCacheTable::relCache[STUD_RELID] = (struct RelCacheEntry*)malloc(sizeof(RelCacheEntry));
//     *(RelCacheTable::relCache[STUD_RELID]) = studCacheEntry;

//     // Student Relation into AttrCache exercise 1

//     struct AttrCacheEntry *studCacheHead = nullptr;
//     prev = nullptr;
//     for(int i = RELCAT_NO_ATTRS+ATTRCAT_NO_ATTRS; i < RELCAT_NO_ATTRS+ATTRCAT_NO_ATTRS+studCacheEntry.relCatEntry.numAttrs; i++)
//     {
//         Attribute attrRecord[ATTRCAT_NO_ATTRS];
//         attrAttrCatBlock.getRecord(attrRecord,i);
//         // printf("attrrecord (openreltable): %s\n", attrRecord[ATTRCAT_REL_NAME_INDEX].sVal);

//         struct AttrCacheEntry *attrCacheattr = (struct AttrCacheEntry*) malloc(sizeof(AttrCacheEntry));
//         AttrCacheTable::recordToAttrCatEntry(attrRecord, &attrCacheattr->attrCatEntry);

//         attrCacheattr->recId.block = ATTRCAT_BLOCK;
//         attrCacheattr->recId.slot = i;
//         attrCacheattr->next = nullptr;
//         if(i == RELCAT_NO_ATTRS+ATTRCAT_NO_ATTRS)
//         {
//             studCacheHead = attrCacheattr;
//         }
//         else
//         {
//             prev->next = attrCacheattr;
//         }

//         prev = attrCacheattr;
//         // attrCacheattr = attrCacheattr->next;
//         // prev->next = attrCacheattr;
//     }
//     // printf("yalla3\n");
//     AttrCacheTable::attrCache[STUD_RELID] = studCacheHead;
// }

// int OpenRelTable::getRelId(char relName[ATTR_SIZE])
// {
//     if(strcmp(relName, RELCAT_RELNAME) == 0) return RELCAT_RELID;
//     if(strcmp(relName, ATTRCAT_RELNAME) == 0) return ATTRCAT_RELID;
//     if(strcmp(relName, "Students") == 0) return 2;

//     return E_RELNOTOPEN;
// }

// OpenRelTable::~OpenRelTable()
// {
//     for(int i = 0; i < MAX_OPEN; i++) {
//         if(RelCacheTable::relCache[i] != nullptr) {
//             free(RelCacheTable::relCache[i]);
//             RelCacheTable::relCache[i] = nullptr;
//         }
//     }
    
//     for(int i = 0; i < MAX_OPEN; i++) {
//         struct AttrCacheEntry* entry = AttrCacheTable::attrCache[i];
//         while(entry != nullptr) {
//             struct AttrCacheEntry* temp = entry;
//             entry = entry->next;
//             free(temp);
//         }
//         AttrCacheTable::attrCache[i] = nullptr;
//     }
//     // printf("relcat and atrrcat removed from cache\n");
// }


// Stage 5

OpenRelTableMetaInfo OpenRelTable::tableMetaInfo[MAX_OPEN];

OpenRelTable::OpenRelTable()
{
    // int STUD_RELID = 2;

    
    // printf("caching started\n");
    for(int i = 0; i< MAX_OPEN; i++)
    {
        RelCacheTable::relCache[i] = nullptr;
        AttrCacheTable::attrCache[i] = nullptr;
        tableMetaInfo[i].free = true;
    }
    /**** setting up Relation Catalog relation in the Relation Cache Table****/
    RecBuffer relCatBlock(RELCAT_BLOCK);

    Attribute relCatRecord[RELCAT_NO_ATTRS];
    relCatBlock.getRecord(relCatRecord, RELCAT_SLOTNUM_FOR_RELCAT);

    struct RelCacheEntry relCacheEntry;
    RelCacheTable::recordToRelCatEntry(relCatRecord, &relCacheEntry.relCatEntry);
    relCacheEntry.recId.block = RELCAT_BLOCK;
    relCacheEntry.recId.slot = RELCAT_SLOTNUM_FOR_RELCAT;

    RelCacheTable::relCache[RELCAT_RELID] = (struct RelCacheEntry*)malloc(sizeof(RelCacheEntry));
    *(RelCacheTable::relCache[RELCAT_RELID]) = relCacheEntry;


    /**** setting up Attribute Catalog relation in the Relation Cache Table ****/
    RecBuffer attrCatBlock(RELCAT_BLOCK);

    Attribute attrCatRecord[ATTRCAT_NO_ATTRS];
    attrCatBlock.getRecord(attrCatRecord, RELCAT_SLOTNUM_FOR_ATTRCAT);
    // printf("yalla0.5: attrCatrecord: %s\n", attrCatRecord[RELCAT_REL_NAME_INDEX].sVal);
    struct RelCacheEntry attrCacheEntry;
    RelCacheTable::recordToRelCatEntry(attrCatRecord, &attrCacheEntry.relCatEntry);
    attrCacheEntry.recId.block = RELCAT_BLOCK;
    attrCacheEntry.recId.slot = RELCAT_SLOTNUM_FOR_ATTRCAT;

    RelCacheTable::relCache[ATTRCAT_RELID] = (struct RelCacheEntry*)malloc(sizeof(RelCacheEntry));
    *(RelCacheTable::relCache[ATTRCAT_RELID]) = attrCacheEntry;
    // printf("yalla1: attrechaceentry: %s\n", attrCacheEntry.relCatEntry.relName);


  /************ Setting up Attribute cache entries ************/
  // (we need to populate attribute cache with entries for the relation catalog
  //  and attribute catalog.)
    RecBuffer attrAttrCatBlock(ATTRCAT_BLOCK);
  /**** setting up Relation Catalog relation in the Attribute Cache Table ****/
    struct AttrCacheEntry *relCacheHead = nullptr;
    struct AttrCacheEntry *prev = nullptr;
    for(int i = 0; i < ATTRCAT_NO_ATTRS; i++)
    {
        Attribute attrRecord[ATTRCAT_NO_ATTRS];
        attrAttrCatBlock.getRecord(attrRecord, i);

        struct AttrCacheEntry *attrCacheattr = (struct AttrCacheEntry*) malloc(sizeof(AttrCacheEntry));
        AttrCacheTable::recordToAttrCatEntry(attrRecord, &attrCacheattr->attrCatEntry);

        attrCacheattr->recId.block = ATTRCAT_BLOCK;
        attrCacheattr->recId.slot = i;

        attrCacheattr->next = nullptr;

        if(i == 0)
        {
            relCacheHead = attrCacheattr;
        }
        else
        {
            prev->next = attrCacheattr;
        }

        prev = attrCacheattr;
        // attrCacheattr = attrCacheattr->next;
        // prev->next = attrCacheattr;
    }

    AttrCacheTable::attrCache[RELCAT_RELID] = relCacheHead;

    // printf("yalla2\n");
    /**** setting up Attribute Catalog relation in the Attribute Cache Table ****/
    struct AttrCacheEntry *attrCacheHead = nullptr;
    prev = nullptr;
    for(int i = RELCAT_NO_ATTRS; i < RELCAT_NO_ATTRS+ATTRCAT_NO_ATTRS; i++)
    {
        Attribute attrRecord[ATTRCAT_NO_ATTRS];
        attrAttrCatBlock.getRecord(attrRecord,i);
        // printf("attrrecord (openreltable): %s\n", attrRecord[ATTRCAT_REL_NAME_INDEX].sVal);

        struct AttrCacheEntry *attrCacheattr = (struct AttrCacheEntry*) malloc(sizeof(AttrCacheEntry));
        AttrCacheTable::recordToAttrCatEntry(attrRecord, &attrCacheattr->attrCatEntry);

        attrCacheattr->recId.block = ATTRCAT_BLOCK;
        attrCacheattr->recId.slot = i;
        attrCacheattr->next = nullptr;
        if(i == RELCAT_NO_ATTRS)
        {
            attrCacheHead = attrCacheattr;
        }
        else
        {
            prev->next = attrCacheattr;
        }

        prev = attrCacheattr;
        // attrCacheattr = attrCacheattr->next;
        // prev->next = attrCacheattr;
    }
    // printf("yalla3\n");

    AttrCacheTable::attrCache[ATTRCAT_RELID] = attrCacheHead;


    /************ Setting up tableMetaInfo entries ************/
    tableMetaInfo[RELCAT_RELID].free = false;
    strcpy(tableMetaInfo[RELCAT_RELID].relName, RELCAT_RELNAME);

    tableMetaInfo[ATTRCAT_RELID].free = false;
    strcpy(tableMetaInfo[ATTRCAT_RELID].relName, ATTRCAT_RELNAME);

}

int OpenRelTable::getRelId(char relName[ATTR_SIZE])
{
    // if(strcmp(relName, RELCAT_RELNAME) == 0) return RELCAT_RELID;
    // if(strcmp(relName, ATTRCAT_RELNAME) == 0) return ATTRCAT_RELID;
    
    for(int i = 0; i < MAX_OPEN; i++) 
    {
        if (strcmp(relName, tableMetaInfo[i].relName) == 0) 
        {
            //   tableMetaInfo[i].free = false;
            return i;
        }
    }
    return E_RELNOTOPEN;
}

int OpenRelTable::getFreeOpenRelTableEntry() {

  for(int i = 0; i < MAX_OPEN; i++) {
    if (tableMetaInfo[i].free) {
        // printf("OpenRelTable::getFreeOpenRelTableEntry: Found free entry at index %d\n", i);
        // tableMetaInfo[i].free = false;
        return i;
    }
  }

  // if found return the relation id, else return E_CACHEFULL.
  return E_CACHEFULL;
}

int OpenRelTable::openRel(char relName[ATTR_SIZE]) 
{
    int relId;
    if ((relId = getRelId(relName)) >= 0) {
        return relId; // already open
    }
    
    // if not found, get a free entry in the OpenRelTable
    if ((relId = getFreeOpenRelTableEntry()) < 0) {
        // printf("OpenRelTable::openRel: No free entry available for relation %s\n", relName);
        return E_CACHEFULL; // no free entry available
    }

    RecId relCatRecId;
    Attribute attrVal;
    strcpy(attrVal.sVal, relName);

    RelCacheTable::resetSearchIndex(RELCAT_RELID);
    // printf("asdfgh\n");
    relCatRecId = BlockAccess::linearSearch(RELCAT_RELID, RELCAT_ATTR_RELNAME, attrVal, EQ);
    // printf("adfsgh\n");
    if (relCatRecId.block == -1 && relCatRecId.slot == -1) {
        // (the relation is not found in the Relation Catalog.)
        return E_RELNOTEXIST;
    }

    RecBuffer relationBuffer(relCatRecId.block);
    union Attribute relationRecord[RELCAT_NO_ATTRS];
    RelCacheEntry *relCacheEntry = nullptr;

    relationBuffer.getRecord(relationRecord, relCatRecId.slot);

    relCacheEntry = (RelCacheEntry*)malloc(sizeof(RelCacheEntry));
    RelCacheTable::recordToRelCatEntry(relationRecord, &(relCacheEntry->relCatEntry));

    relCacheEntry->recId.block = relCatRecId.block;
    relCacheEntry->recId.slot = relCatRecId.slot;

    RelCacheTable::relCache[relId] = relCacheEntry;

    // RecBuffer attributeBuffer(ATTRCAT_BLOCK);


    union Attribute attrRecord[ATTRCAT_NO_ATTRS];
    struct AttrCacheEntry *attrCacheHead = nullptr;
    struct AttrCacheEntry *prev = nullptr;
    RelCacheTable::resetSearchIndex(ATTRCAT_RELID);
    // printf("Number of attributes: %d\n", relCacheEntry->relCatEntry.numAttrs);
    for (int i = 0; i < relCacheEntry->relCatEntry.numAttrs; i++) 
    {

        RecId attrCatRecId = BlockAccess::linearSearch(ATTRCAT_RELID, RELCAT_ATTR_RELNAME, attrVal, EQ);
        // printf("Attribute Catalog Record ID - Block: %d, Slot: %d\n", attrCatRecId.block, attrCatRecId.slot);
        RecBuffer attributeBuffer(attrCatRecId.block);
        // if(!attrCacheHead)
        // {
        //     attrCacheHead = (struct AttrCacheEntry*)malloc(sizeof(struct AttrCacheEntry));
        //     prev = attrCacheHead;
        // }
        attributeBuffer.getRecord(attrRecord, attrCatRecId.slot);
        struct AttrCacheEntry *attrCacheEntry = (struct AttrCacheEntry*)malloc(sizeof(struct AttrCacheEntry));
        AttrCacheTable::recordToAttrCatEntry(attrRecord, &(attrCacheEntry->attrCatEntry));
        attrCacheEntry->recId.block = attrCatRecId.block;
        attrCacheEntry->recId.slot = attrCatRecId.slot; // or i + slot, depending on your logic
        attrCacheEntry->next = nullptr;

        if (i == 0) {
            attrCacheHead = attrCacheEntry;
        } else {
            prev->next = attrCacheEntry; // <-- the missing link
        }
        prev = attrCacheEntry; // move prev forward

        // printf("Attribute %d: %s\n", i, attrCacheEntry->attrCatEntry.attrName);
    }
    AttrCacheTable::attrCache[relId] = attrCacheHead;

    // Update the tableMetaInfo
    tableMetaInfo[relId].free = false;
    strcpy(tableMetaInfo[relId].relName, relName);

    // printf("openRel: %s, relId: %d\n", relName, relId);
    return relId; // return the relation id
}

// // Stage 5 - closeRel without writeback
// int OpenRelTable::closeRel(int relId) 
// {
//     if (relId == 0 || relId == 1) {
//     return E_NOTPERMITTED;
//     }

//     if (relId < 0 || relId >= MAX_OPEN) {
//     return E_OUTOFBOUND;
//     }

//     if (tableMetaInfo[relId].free) {
//     return E_RELNOTOPEN;
//     }

//     // free the memory allocated in the relation and attribute caches which was
//     // allocated in the OpenRelTable::openRel() function
//     free(RelCacheTable::relCache[relId]);
//     AttrCacheEntry *attrCacheHead = AttrCacheTable::attrCache[relId];
//     while (attrCacheHead != nullptr) {
//         AttrCacheEntry *temp = attrCacheHead;
//         attrCacheHead = attrCacheHead->next;
//         free(temp);
//     }
//     // AttrCacheTable::attrCache[relId] = nullptr; // reset the attribute cache for this relation
//     // free(AttrCacheTable::attrCache[relId]);


//     tableMetaInfo[relId].free = true;
//     tableMetaInfo[relId].relName[0] = '\0'; // reset the relation name



//     RelCacheTable::relCache[relId] = nullptr;
//     // update `tableMetaInfo` to set `relId` as a free slot
//     // update `relCache` and `attrCache` to set the entry at `relId` to nullptr

//     return SUCCESS;
// }


// //Stage 7 - closeRel with writeback
// int OpenRelTable::closeRel(int relId) 
// {
//     if (relId == 0 || relId == 1) {
//         return E_NOTPERMITTED;
//     }

//     if (relId < 0 || relId >= MAX_OPEN) {
//         return E_OUTOFBOUND;
//     }

//     if (tableMetaInfo[relId].free) {
//         return E_RELNOTOPEN;
//     }

//     if(RelCacheTable::relCache[relId]->dirty) 
//     {
//         Attribute relCatRecord[RELCAT_NO_ATTRS];
//         RelCacheTable::relCatEntryToRecord(&(RelCacheTable::relCache[relId]->relCatEntry), relCatRecord);

//         RecId recId;
//         recId.block = RelCacheTable::relCache[relId]->recId.block;
//         recId.slot = RelCacheTable::relCache[relId]->recId.slot;

//         RecBuffer relCatBuffer(recId.block);
//         relCatBuffer.setRecord(relCatRecord, recId.slot);
//     }

//     // free the memory allocated in the relation and attribute caches which was
//     // allocated in the OpenRelTable::openRel() function
//     free(RelCacheTable::relCache[relId]);

//     //* because we are not modifying the attribute cache at this stage,
// 	//* write-back is not required. We will do it in subsequent
//   	//* stages when it becomes needed)
//     AttrCacheEntry *attrCacheHead = AttrCacheTable::attrCache[relId];
//     while (attrCacheHead != nullptr) {
//         AttrCacheEntry *temp = attrCacheHead;
//         attrCacheHead = attrCacheHead->next;
//         free(temp);
//     }
//     // AttrCacheTable::attrCache[relId] = nullptr; // reset the attribute cache for this relation
//     // free(AttrCacheTable::attrCache[relId]);


//     tableMetaInfo[relId].free = true;
//     tableMetaInfo[relId].relName[0] = '\0'; // reset the relation name



//     RelCacheTable::relCache[relId] = nullptr;
//     AttrCacheTable::attrCache[relId] = nullptr;
//     // update `tableMetaInfo` to set `relId` as a free slot
//     // update `relCache` and `attrCache` to set the entry at `relId` to nullptr

//     return SUCCESS;
// }

// Stage-11 CloseRel - with AttrCache-writeback
int OpenRelTable::closeRel(int relId)
{
    if (relId == RELCAT_RELID || relId == ATTRCAT_RELID) {
        return E_NOTPERMITTED;
    }

    if (relId < 0 || relId >= MAX_OPEN) {
        return E_OUTOFBOUND;
    }

    if (tableMetaInfo[relId].free) {
        return E_RELNOTOPEN;
    }

    if(RelCacheTable::relCache[relId]->dirty) 
    {
        Attribute relCatRecord[RELCAT_NO_ATTRS];
        RelCacheTable::relCatEntryToRecord(&(RelCacheTable::relCache[relId]->relCatEntry), relCatRecord);

        RecId recId;
        recId.block = RelCacheTable::relCache[relId]->recId.block;
        recId.slot = RelCacheTable::relCache[relId]->recId.slot;

        RecBuffer relCatBuffer(recId.block);
        relCatBuffer.setRecord(relCatRecord, recId.slot);
    }

    free(RelCacheTable::relCache[relId]);

    AttrCacheEntry *attrCacheHead = AttrCacheTable::attrCache[relId];
    while (attrCacheHead) {
        if(attrCacheHead->dirty)
        {
            Attribute attrCatRecord[ATTRCAT_NO_ATTRS];
            AttrCacheTable::attrCatEntryToRecord(&(attrCacheHead->attrCatEntry), attrCatRecord);

            RecBuffer attrCatBlock(attrCacheHead->recId.block);
            attrCatBlock.setRecord(attrCatRecord, attrCacheHead->recId.slot);
        }

        AttrCacheEntry * temp = attrCacheHead;
        attrCacheHead = attrCacheHead->next;
        free(temp);
    }
    // AttrCacheTable::attrCache[relId] = nullptr; // reset the attribute cache for this relation
    // free(AttrCacheTable::attrCache[relId]);


    tableMetaInfo[relId].free = true;
    tableMetaInfo[relId].relName[0] = '\0'; // reset the relation name

    RelCacheTable::relCache[relId] = nullptr;
    AttrCacheTable::attrCache[relId] = nullptr;
    // update `tableMetaInfo` to set `relId` as a free slot
    // update `relCache` and `attrCache` to set the entry at `relId` to nullptr

    return SUCCESS;  
}

// OpenRelTable::~OpenRelTable()
// {
//     // for(int i = 0; i < MAX_OPEN; i++) {
//     //     if(RelCacheTable::relCache[i] != nullptr) {
//     //         free(RelCacheTable::relCache[i]);
//     //         RelCacheTable::relCache[i] = nullptr;
//     //     }
//     // }
    
//     // for(int i = 0; i < MAX_OPEN; i++) {
//     //     struct AttrCacheEntry* entry = AttrCacheTable::attrCache[i];
//     //     while(entry != nullptr) {
//     //         struct AttrCacheEntry* temp = entry;
//     //         entry = entry->next;
//     //         free(temp);
//     //     }
//     //     AttrCacheTable::attrCache[i] = nullptr;
//     // }

//     for (int i = 0; i < MAX_OPEN; ++i) 
//     {
//         if (!tableMetaInfo[i].free) 
//         {
//             OpenRelTable::closeRel(i); // we will implement this function later
//         }
//     }
//     // printf("relcat and atrrcat removed from cache\n");
// }

// Stage 8 - destructor
OpenRelTable::~OpenRelTable()
{
    for (int i = 2; i < MAX_OPEN; ++i) 
    {
        if (!tableMetaInfo[i].free) 
        {
            OpenRelTable::closeRel(i); // we will implement this function later
        }
    }

    if(RelCacheTable::relCache[ATTRCAT_RELID]->dirty)
    {
        RelCatEntry relCatEntry;
        RelCacheTable::getRelCatEntry(ATTRCAT_RELID, &relCatEntry);

        Attribute relCatRecord[RELCAT_NO_ATTRS];
        RelCacheTable::relCatEntryToRecord(&relCatEntry, relCatRecord);

        RecId recId;
        recId.block = RelCacheTable::relCache[ATTRCAT_RELID]->recId.block;
        recId.slot = RelCacheTable::relCache[ATTRCAT_RELID]->recId.slot;

        RecBuffer relCatBuffer(recId.block);
        relCatBuffer.setRecord(relCatRecord, recId.slot);
    }
    // free the memory allocated in the relation and attribute caches which was
    // allocated in the OpenRelTable::openRel() function
    free(RelCacheTable::relCache[ATTRCAT_RELID]);

    if(RelCacheTable::relCache[RELCAT_RELID]->dirty)
    {
        RelCatEntry relCatEntry;
        RelCacheTable::getRelCatEntry(RELCAT_RELID, &relCatEntry);

        Attribute relCatRecord[RELCAT_NO_ATTRS];
        RelCacheTable::relCatEntryToRecord(&relCatEntry, relCatRecord);

        RecId recId;
        recId.block = RelCacheTable::relCache[RELCAT_RELID]->recId.block;
        recId.slot = RelCacheTable::relCache[RELCAT_RELID]->recId.slot;

        RecBuffer relCatBuffer(recId.block);
        relCatBuffer.setRecord(relCatRecord, recId.slot);
    }
    free(RelCacheTable::relCache[RELCAT_RELID]);

    for(int i = ATTRCAT_RELID; i >= RELCAT_RELID; i--)
    {
        AttrCacheEntry *curr = AttrCacheTable::attrCache[i], *next = nullptr;
        for(int j = 0; j < ATTRCAT_NO_ATTRS; j++)
        {
            next = curr->next;

            if(curr->dirty)
            {
                AttrCatEntry attrCatEntry;
                AttrCacheTable::getAttrCatEntry(i, j, &attrCatEntry);

                Attribute attrCatRecord[ATTRCAT_NO_ATTRS];
                AttrCacheTable::attrCatEntryToRecord(&attrCatEntry, attrCatRecord);

                RecId recId;
                recId.block = curr->recId.block;
                recId.slot = curr->recId.slot;

                RecBuffer attrCatBuffer(recId.block);
                attrCatBuffer.setRecord(attrCatRecord, recId.slot);
            }
            free(curr);
            curr = next;
        }
    }
    
    // printf("relcat and atrrcat removed from cache\n");
}


