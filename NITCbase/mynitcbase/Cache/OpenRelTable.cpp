#include "OpenRelTable.h"
#include <cstring>
#include <stdlib.h>
// #include <iostream> //for verification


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


// Stage 4

OpenRelTable::OpenRelTable()
{
    int STUD_RELID = 2;

    
    // printf("caching started\n");
    for(int i = 0; i< MAX_OPEN; i++)
    {
        RelCacheTable::relCache[i] = nullptr;
        AttrCacheTable::attrCache[i] = nullptr;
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
    

    // Studnet Relation into RelCache Stage exercise 1

    RecBuffer studCatBlock(RELCAT_BLOCK);

    Attribute studCatRecord[RELCAT_NO_ATTRS];
    studCatBlock.getRecord(studCatRecord, STUD_RELID);

    struct RelCacheEntry studCacheEntry;
    RelCacheTable::recordToRelCatEntry(studCatRecord, &studCacheEntry.relCatEntry);
    studCacheEntry.recId.block = RELCAT_BLOCK;
    studCacheEntry.recId.slot = STUD_RELID;

    RelCacheTable::relCache[STUD_RELID] = (struct RelCacheEntry*)malloc(sizeof(RelCacheEntry));
    *(RelCacheTable::relCache[STUD_RELID]) = studCacheEntry;

    // Student Relation into AttrCache exercise 1

    struct AttrCacheEntry *studCacheHead = nullptr;
    prev = nullptr;
    for(int i = RELCAT_NO_ATTRS+ATTRCAT_NO_ATTRS; i < RELCAT_NO_ATTRS+ATTRCAT_NO_ATTRS+studCacheEntry.relCatEntry.numAttrs; i++)
    {
        Attribute attrRecord[ATTRCAT_NO_ATTRS];
        attrAttrCatBlock.getRecord(attrRecord,i);
        // printf("attrrecord (openreltable): %s\n", attrRecord[ATTRCAT_REL_NAME_INDEX].sVal);

        struct AttrCacheEntry *attrCacheattr = (struct AttrCacheEntry*) malloc(sizeof(AttrCacheEntry));
        AttrCacheTable::recordToAttrCatEntry(attrRecord, &attrCacheattr->attrCatEntry);

        attrCacheattr->recId.block = ATTRCAT_BLOCK;
        attrCacheattr->recId.slot = i;
        attrCacheattr->next = nullptr;
        if(i == RELCAT_NO_ATTRS+ATTRCAT_NO_ATTRS)
        {
            studCacheHead = attrCacheattr;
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
    AttrCacheTable::attrCache[STUD_RELID] = studCacheHead;
}

int OpenRelTable::getRelId(char relName[ATTR_SIZE])
{
    if(strcmp(relName, RELCAT_RELNAME) == 0) return RELCAT_RELID;
    if(strcmp(relName, ATTRCAT_RELNAME) == 0) return ATTRCAT_RELID;
    if(strcmp(relName, "Students") == 0) return 2;

    return E_RELNOTOPEN;
}

OpenRelTable::~OpenRelTable()
{
    for(int i = 0; i < MAX_OPEN; i++) {
        if(RelCacheTable::relCache[i] != nullptr) {
            free(RelCacheTable::relCache[i]);
            RelCacheTable::relCache[i] = nullptr;
        }
    }
    
    for(int i = 0; i < MAX_OPEN; i++) {
        struct AttrCacheEntry* entry = AttrCacheTable::attrCache[i];
        while(entry != nullptr) {
            struct AttrCacheEntry* temp = entry;
            entry = entry->next;
            free(temp);
        }
        AttrCacheTable::attrCache[i] = nullptr;
    }
    // printf("relcat and atrrcat removed from cache\n");
}
