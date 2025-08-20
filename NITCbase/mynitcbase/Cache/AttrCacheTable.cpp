#include "AttrCacheTable.h"
#include <cstring>
#include <iostream> //for verification

// // Stage 3 - basic cache
// AttrCacheEntry *AttrCacheTable::attrCache[MAX_OPEN];

// int AttrCacheTable::getAttrCatEntry(int relId, int attrOffset, AttrCatEntry *attrCatBuf)
// {
//     if(relId < 0 || relId > MAX_OPEN)
//     {
//         return E_OUTOFBOUND;
//     }

//     if(attrCache[relId] == nullptr)
//     {
//         return E_RELNOTOPEN;
//     }

//     for(AttrCacheEntry *entry = attrCache[relId]; 
//         entry != nullptr;
//         entry = entry->next)
//     {
//         if(entry->attrCatEntry.offset == attrOffset)
//         {
//             // printf("code was here...offset %d found in getAttrCatEntry\n", attrOffset);
//             strcpy(attrCatBuf->relName, entry->attrCatEntry.relName);
//             strcpy(attrCatBuf->attrName, entry->attrCatEntry.attrName);
//             attrCatBuf->attrType = (int)entry->attrCatEntry.attrType;
//             attrCatBuf->primaryFlag = (bool)entry->attrCatEntry.primaryFlag;
//             attrCatBuf->rootBlock = (int)entry->attrCatEntry.rootBlock;
//             attrCatBuf->offset = (int)entry->attrCatEntry.offset;

//             return SUCCESS;
//         }
//     }
//     return E_ATTRNOTEXIST;
// }

// void AttrCacheTable::recordToAttrCatEntry(union Attribute record[ATTRCAT_NO_ATTRS], 
//                                             AttrCatEntry* attrCatEntry)
// {
//     strcpy(attrCatEntry->relName, record[ATTRCAT_REL_NAME_INDEX].sVal);
//     strcpy(attrCatEntry->attrName, record[ATTRCAT_ATTR_NAME_INDEX].sVal);
//     attrCatEntry->attrType = record[ATTRCAT_ATTR_TYPE_INDEX].nVal;
//     attrCatEntry->rootBlock = record[ATTRCAT_ROOT_BLOCK_INDEX].nVal;
//     attrCatEntry->offset = record[ATTRCAT_OFFSET_INDEX].nVal;
// }

// Stage 4 cache for select implementation

AttrCacheEntry *AttrCacheTable::attrCache[MAX_OPEN];

int AttrCacheTable::getAttrCatEntry(int relId, int attrOffset, AttrCatEntry *attrCatBuf)
{
    if(relId < 0 || relId > MAX_OPEN)
    {
        return E_OUTOFBOUND;
    }
    if(attrCache[relId] == nullptr)
    {
        return E_RELNOTOPEN;
    }

    for(AttrCacheEntry *entry = attrCache[relId]; 
        entry != nullptr;
        entry = entry->next)
    {
        if(entry->attrCatEntry.offset == attrOffset)
        {
            // printf("code was here...offset %d found in getAttrCatEntry\n", attrOffset);
            strcpy(attrCatBuf->relName, entry->attrCatEntry.relName);
            strcpy(attrCatBuf->attrName, entry->attrCatEntry.attrName);
            attrCatBuf->attrType = (float)entry->attrCatEntry.attrType;
            attrCatBuf->primaryFlag = (float)entry->attrCatEntry.primaryFlag;
            attrCatBuf->rootBlock = (float)entry->attrCatEntry.rootBlock;
            attrCatBuf->offset = (float)entry->attrCatEntry.offset;

            return SUCCESS;
        }
    }
    return E_ATTRNOTEXIST;
}

int AttrCacheTable::getAttrCatEntry(int relId, char attrName[ATTR_SIZE], AttrCatEntry *attrCatBuf)
{
    // printf("getAttrCatEntry called with relId: %d, attrName: %s\n", relId, attrName);
    if(relId < 0 || relId > MAX_OPEN)
    {
        return E_OUTOFBOUND;
    }
    if(attrCache[relId] == nullptr)
    {
        return E_RELNOTOPEN;
    }

    for(AttrCacheEntry *entry = attrCache[relId]; 
        entry != nullptr;
        entry = entry->next)
    {
        // printf("comparing %s and %s\n",entry->attrCatEntry.attrName, attrName);
        if(strcmp(entry->attrCatEntry.attrName, attrName) == 0)
        {
            // printf("code was here...offset %d found in getAttrCatEntry\n", entry->attrCatEntry.offset);
            strcpy(attrCatBuf->relName, entry->attrCatEntry.relName);
            strcpy(attrCatBuf->attrName, entry->attrCatEntry.attrName);
            attrCatBuf->attrType = (float)entry->attrCatEntry.attrType;
            attrCatBuf->primaryFlag = (float)entry->attrCatEntry.primaryFlag;
            attrCatBuf->rootBlock = (float)entry->attrCatEntry.rootBlock;
            attrCatBuf->offset = (float)entry->attrCatEntry.offset;

            return SUCCESS;
        }
    }
    return E_ATTRNOTEXIST;
}


void AttrCacheTable::recordToAttrCatEntry(union Attribute record[ATTRCAT_NO_ATTRS], 
                                            AttrCatEntry* attrCatEntry)
{
    strcpy(attrCatEntry->relName, record[ATTRCAT_REL_NAME_INDEX].sVal);
    strcpy(attrCatEntry->attrName, record[ATTRCAT_ATTR_NAME_INDEX].sVal);
    attrCatEntry->attrType = record[ATTRCAT_ATTR_TYPE_INDEX].nVal;
    attrCatEntry->rootBlock = record[ATTRCAT_ROOT_BLOCK_INDEX].nVal;
    attrCatEntry->offset = record[ATTRCAT_OFFSET_INDEX].nVal;
}

void AttrCacheTable::attrCatEntryToRecord(AttrCatEntry *attrCatEntry, 
                                            union Attribute record[ATTRCAT_NO_ATTRS])
{
    strcpy(record[ATTRCAT_REL_NAME_INDEX].sVal, attrCatEntry->relName);
    strcpy(record[ATTRCAT_ATTR_NAME_INDEX].sVal, attrCatEntry->attrName);
    record[ATTRCAT_ATTR_TYPE_INDEX].nVal = (float)attrCatEntry->attrType;
    record[ATTRCAT_PRIMARY_FLAG_INDEX].nVal = (float)attrCatEntry->primaryFlag;
    record[ATTRCAT_ROOT_BLOCK_INDEX].nVal = (float)attrCatEntry->rootBlock;
    record[ATTRCAT_OFFSET_INDEX].nVal = (float)attrCatEntry->offset;
}

// some repetition do not uncomment
// // int AttrCacheTable::getAttrCatEntry(int relId, char attrName[ATTR_SIZE],
// //                                     AttrCatEntry *attrCatBuf)
// // {
// //     if(relId < 0 || relId > MAX_OPEN)
// //     {
// //         return E_OUTOFBOUND;
// //     }
// //     if(attrCache[relId] == nullptr)
// //     {
// //         return E_RELNOTOPEN;
// //     }

// //     for(AttrCacheEntry *entry = attrCache[relId]; 
// //         entry != nullptr;
// //         entry = entry->next)
// //     {
// //         if(strcmp(entry->attrCatEntry.attrName, attrCatBuf->attrName) == 0)
// //         {
// //             // printf("code was here...offset %d found in getAttrCatEntry\n", attrOffset);
// //             strcpy(attrCatBuf->relName, entry->attrCatEntry.relName);
// //             strcpy(attrCatBuf->attrName, entry->attrCatEntry.attrName);
// //             attrCatBuf->attrType = (int)entry->attrCatEntry.attrType;
// //             attrCatBuf->primaryFlag = (bool)entry->attrCatEntry.primaryFlag;
// //             attrCatBuf->rootBlock = (int)entry->attrCatEntry.rootBlock;
// //             attrCatBuf->offset = (int)entry->attrCatEntry.offset;

// //             return SUCCESS;
// //         }
// //     }

// // }
