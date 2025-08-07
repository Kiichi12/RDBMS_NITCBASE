#include "RelCacheTable.h"
#include <cstring>
#include <iostream> //forverification

// // Stage 3 - basic cache
// RelCacheEntry *RelCacheTable::relCache[MAX_OPEN];

// int RelCacheTable::getRelCatEntry(int relId, RelCatEntry *relCatBuf)
// {
//     if(relId < 0 || relId >= MAX_OPEN)
//     {
//         return E_OUTOFBOUND;
//     }

//     if(relCache[relId] == nullptr)
//     {
//         return E_RELNOTOPEN;
//     }

//     *relCatBuf = relCache[relId]->relCatEntry;
//     // printf("got it! i : %d\n%s\n", relId, relCatBuf->relName);

//     return SUCCESS;
// }


// void RelCacheTable::recordToRelCatEntry(union Attribute record[RELCAT_NO_ATTRS], 
//                                         RelCatEntry* relCatEntry)
//     {
//         strcpy(relCatEntry->relName, record[RELCAT_REL_NAME_INDEX].sVal);
//         relCatEntry->numAttrs = (int)record[RELCAT_NO_ATTRIBUTES_INDEX].nVal;
//         relCatEntry->numRecs = (int)record[RELCAT_NO_RECORDS_INDEX].nVal;
//         relCatEntry->firstBlk = (int)record[RELCAT_FIRST_BLOCK_INDEX].nVal;
//         relCatEntry->lastBlk = (int)record[RELCAT_LAST_BLOCK_INDEX].nVal;
//         relCatEntry->numSlotsPerBlk = (int)record[RELCAT_NO_SLOTS_PER_BLOCK_INDEX].nVal;  
//     }

//Stage 4 - Cache for implemeting select

RelCacheEntry *RelCacheTable::relCache[MAX_OPEN];

int RelCacheTable::getRelCatEntry(int relId, RelCatEntry *relCatBuf)
{
    if(relId < 0 || relId >= MAX_OPEN)
    {
        return E_OUTOFBOUND;
    }

    if(relCache[relId] == nullptr)
    {
        return E_RELNOTOPEN;
    }
    // printf("in relcatentry- relid:%d\n", relId);

    *relCatBuf = relCache[relId]->relCatEntry;
    // printf("got it! i : %d\n%s\n", relId, relCatBuf->relName);
    // printf("relcatentry: %s\n", relCatBuf->relName);

    return SUCCESS;
}


void RelCacheTable::recordToRelCatEntry(union Attribute record[RELCAT_NO_ATTRS], 
                                        RelCatEntry* relCatEntry)
    {
        strcpy(relCatEntry->relName, record[RELCAT_REL_NAME_INDEX].sVal);
        relCatEntry->numAttrs = (int)record[RELCAT_NO_ATTRIBUTES_INDEX].nVal;
        relCatEntry->numRecs = (int)record[RELCAT_NO_RECORDS_INDEX].nVal;
        relCatEntry->firstBlk = (int)record[RELCAT_FIRST_BLOCK_INDEX].nVal;
        relCatEntry->lastBlk = (int)record[RELCAT_LAST_BLOCK_INDEX].nVal;
        relCatEntry->numSlotsPerBlk = (int)record[RELCAT_NO_SLOTS_PER_BLOCK_INDEX].nVal;  

        // // Stage 4 modification - add num of blocks used
        // relCatEntry->numBlocks = (int) relCatEntry->lastBlk - (int) relCatEntry->firstBlk + 1; 
    }

int RelCacheTable::getSearchIndex(int relId, RecId *searchIndex)
{
    if(relId < 0 || relId > MAX_OPEN)
    {
        return E_OUTOFBOUND;
    }
    if(relCache[relId] == nullptr)
    {
        return E_RELNOTOPEN;
    }

    *searchIndex = relCache[relId]->searchIndex;
    return SUCCESS;
}

int RelCacheTable::setSearchIndex(int relId, RecId* searchIndex)
{
    if(relId < 0 || relId > MAX_OPEN)
    {
        return E_OUTOFBOUND;
    }
    if(relCache[relId] == nullptr)
    {
        return E_RELNOTOPEN;
    }

    relCache[relId]->searchIndex = *searchIndex;

    return SUCCESS;
}

int RelCacheTable::resetSearchIndex(int relId)
{
    if(relId < 0 || relId > MAX_OPEN)
    {
        return E_OUTOFBOUND;
    }
    if(relCache[relId] == nullptr)
    {
        return E_RELNOTOPEN;
    }

    relCache[relId]->searchIndex.block = -1;
    relCache[relId]->searchIndex.slot = -1;

    return SUCCESS;
}
