#include "BlockAccess.h"
#include <stdio.h>
#include <cstring>

// //Stage 4 select

// RecId BlockAccess::linearSearch(int relId, char *attrName, Attribute attrVal, int op)
// {
//     // printf("asdjhf\n");
//     RecId prevRecId;
//     RelCacheTable::getSearchIndex(relId, &prevRecId);
//     // printf("linearseacrch 1\n");
//     int block = prevRecId.block;
//     int slot = prevRecId.slot+1;
//     // printf("here\n");
//     if(prevRecId.block == -1 && prevRecId.slot == -1)
//     {
//         RelCatEntry * relcatEntry = new RelCatEntry;
//         // printf("last\n");
//         RelCacheTable::getRelCatEntry(relId, relcatEntry);
//         // printf("here2\n");
//         block = relcatEntry->firstBlk;
//         slot = 0;
//         // printf("here3\n");
//     }
//     // printf("linearseacrch 2\n");
//     // else
//     // {
        
//     // }
//     RelCatEntry relcatEntry;
//     // printf("last\n");
//     RelCacheTable::getRelCatEntry(relId, &relcatEntry);
//     while(block != -1)
//     {
//         RecBuffer currBlock(block);
        
//         struct HeadInfo head;
//         currBlock.getHeader(&head);
//         // printf("linearseacrch 3\n");
//         union Attribute rec[head.numAttrs];
//         // printf("linearseacrch 4\n");
//         unsigned char slotMap[head.numSlots];
//         currBlock.getSlotMap(slotMap);
//         // printf("linearseacrch 5, slot number:%d\n", slot);
//         if(slot >= relcatEntry.numSlotsPerBlk)
//         {
//             // printf("BlockAccess::linearSearch: Slot number %d exceeds the number of slots in block %d\n", slot, block);
//             // printf("BlockAccess::linearSearch: Moving to next block %d\n", head.rblock);
//             // Move to the next block
//             if(head.rblock == -1)
//             {
//                 // printf("BlockAccess::linearSearch: No more blocks to search.\n");
//                 return RecId{-1, -1};
//             }
        
//             block = head.rblock;
//             slot = 0;
//             // printf("BlockAccess::linearSearch: Moving to next block %d\n", block);
//             continue;
//         }
        
//         if(slotMap[slot] == SLOT_UNOCCUPIED)
//         {
//             slot++;
//             continue;
//         }

//         currBlock.getRecord(rec, slot);
//         // int attrOffset;
//         // AttrCatEntry * attrCatEntry;
//         // for(int j = 0; j < head.numAttrs; j++)
//         // {
//         //     // AttrCatEntry * attrCatEntry;
//         //     AttrCacheTable::getAttrCatEntry(relId, j, attrCatEntry);

//         //     if(strcmp(attrName, attrCatEntry->attrName) == 0)
//         //     {
//         //         attrOffset = j;
//         //         break;
//         //     }
//         // }

//         AttrCatEntry * attrCatEntry = new AttrCatEntry;
//         AttrCacheTable::getAttrCatEntry(relId, attrName, attrCatEntry);
//         // printf("BlockAccess::linearSearch: attrName: %s, attrVal: %s\n", attrName, attrVal.sVal);
//         int attrOffset = attrCatEntry->offset;

//         // printf("BlockAccess::linearSearch: attrOffset: %d\n", attrOffset);
//         Attribute currAttr = rec[attrOffset];

//         // printf("BlockAccess::linearSearch: currAttr: %s\n", currAttr.sVal);

//         int cmpVal = compareAttrs(attrVal, currAttr, attrCatEntry->attrType);
//         // printf("BlockAccess::linearSearch: cmpVal: %d\n", cmpVal);
//         if (
//             (op == NE && cmpVal != 0) ||    // if op is "not equal to"
//             (op == LT && cmpVal < 0) ||     // if op is "less than"
//             (op == LE && cmpVal <= 0) ||    // if op is "less than or equal to"
//             (op == EQ && cmpVal == 0) ||    // if op is "equal to"
//             (op == GT && cmpVal > 0) ||     // if op is "greater than"
//             (op == GE && cmpVal >= 0)       // if op is "greater than or equal to"
//         ) 
//         {
//             /*
//             set the search index in the relation cache as
//             the record id of the record that satisfies the given condition
//             (use RelCacheTable::setSearchIndex function)
//             */

//             RecId recId{block, slot};
//             RelCacheTable::setSearchIndex(relId, &recId);            
//             // printf("BlockAccess::linearSearch: Found record at block %d, slot %d\n", block, slot);
//             return RecId{block, slot};
//         }
//         slot++;
//     }
//     return RecId{-1, -1};
// }


// Stage 6 writeback

// In BlockAccess.cpp
int BlockAccess::nOfComp = 0;  // Initialize to 0
RecId BlockAccess::linearSearch(int relId, char *attrName, Attribute attrVal, int op)
{
    // printf("asdjhf\n");
    RecId prevRecId;
    RelCacheTable::getSearchIndex(relId, &prevRecId);
    // printf("linearseacrch 1\n");
    int block = -1;
    int slot = -1;
    // printf("here\n");
    if(prevRecId.block == -1 && prevRecId.slot == -1)
    {
        RelCatEntry relCatEntry;
        // printf("last\n");
        RelCacheTable::getRelCatEntry(relId, &relCatEntry);
        // printf("here2\n");
        block = relCatEntry.firstBlk;
        slot = 0;
        // printf("here3\n");
    }
    else
    {
        block = prevRecId.block;
        slot = prevRecId.slot+1;
    }

    RelCatEntry relcatEntry;
    // printf("last\n");
    RelCacheTable::getRelCatEntry(relId, &relcatEntry);
    while(block != -1)
    {
        RecBuffer currBlock(block);
        
        struct HeadInfo head;
        currBlock.getHeader(&head);
        
        unsigned char slotMap[head.numSlots];
        currBlock.getSlotMap(slotMap);
        // printf("linearseacrch 5, slot number:%d\n", slot);
        if(slot >= relcatEntry.numSlotsPerBlk)
        {
            // printf("BlockAccess::linearSearch: Slot number %d exceeds the number of slots in block %d\n", slot, block);
            // printf("BlockAccess::linearSearch: Moving to next block %d\n", head.rblock);
            // Move to the next block
            if(head.rblock == -1)
            {
                // printf("BlockAccess::linearSearch: No more blocks to search.\n");
                return RecId{-1, -1};
            }
        
            block = head.rblock;
            slot = 0;
            // printf("BlockAccess::linearSearch: Moving to next block %d\n", block);
            continue;
        }
        
        if(slotMap[slot] == SLOT_UNOCCUPIED)
        {
            slot++;
            continue;
        }

        union Attribute rec[head.numAttrs];
        currBlock.getRecord(rec, slot);

        AttrCatEntry attrCatEntry;
        AttrCacheTable::getAttrCatEntry(relId, attrName, &attrCatEntry);
        // printf("BlockAccess::linearSearch: attrName: %s, attrVal: %s\n", attrName, attrVal.sVal);
        int attrOffset = attrCatEntry.offset;

        // printf("BlockAccess::linearSearch: attrOffset: %d\n", attrOffset);
        Attribute currAttr = rec[attrOffset];

        // printf("BlockAccess::linearSearch: currAttr: %s\n", currAttr.sVal);

        int cmpVal = compareAttrs(currAttr, attrVal, attrCatEntry.attrType);
        // printf("BlockAccess::linearSearch: cmpVal: %d\n", cmpVal);
        if (
            (op == NE && cmpVal != 0) ||    // if op is "not equal to"
            (op == LT && cmpVal < 0) ||     // if op is "less than"
            (op == LE && cmpVal <= 0) ||    // if op is "less than or equal to"
            (op == EQ && cmpVal == 0) ||    // if op is "equal to"
            (op == GT && cmpVal > 0) ||     // if op is "greater than"
            (op == GE && cmpVal >= 0)       // if op is "greater than or equal to"
        ) 
        {
            // for stage 10 exercise
            nOfComp++;
            /*
            set the search index in the relation cache as
            the record id of the record that satisfies the given condition
            (use RelCacheTable::setSearchIndex function)
            */

            RecId recId{block, slot};
            RelCacheTable::setSearchIndex(relId, &recId);            
            // printf("BlockAccess::linearSearch: Found record at block %d, slot %d\n", block, slot);
            return RecId{block, slot};
        }
        slot++;
    }
    return RecId{-1, -1};
}

// Stage 6 specific for writeback

int BlockAccess::renameRelation(char oldName[ATTR_SIZE], char newName[ATTR_SIZE])
{
    // int relId = OpenRelTable::getRelId(oldName);
    RelCacheTable::resetSearchIndex(RELCAT_RELID);

    Attribute newrelationname;
    strcpy(newrelationname.sVal, newName);

    RecId searchIndex = BlockAccess::linearSearch(RELCAT_RELID, RELCAT_ATTR_RELNAME, newrelationname, EQ);

    if(searchIndex.block != -1 && searchIndex.slot != -1)
    {
        return E_RELEXIST;
    }

    RelCacheTable::resetSearchIndex(RELCAT_RELID);

    Attribute oldrelationname;
    strcpy(oldrelationname.sVal, oldName);

    searchIndex = BlockAccess::linearSearch(RELCAT_RELID, RELCAT_ATTR_RELNAME, oldrelationname, EQ);
    
    if(searchIndex.block == -1 && searchIndex.slot == -1)
    {
        return E_RELNOTEXIST;
    }

    RecBuffer relCatBlock(RELCAT_BLOCK);
    Attribute rec[RELCAT_NO_ATTRS];

    relCatBlock.getRecord(rec, searchIndex.slot);
    // printf("from block %d, slot %d, old name: %s, new name: %s\n", searchIndex.block, searchIndex.slot, rec[RELCAT_REL_NAME_INDEX].sVal, newName);
    strcpy(rec[RELCAT_REL_NAME_INDEX].sVal, newName);
    

    relCatBlock.setRecord(rec, searchIndex.slot);

    RelCacheTable::resetSearchIndex(ATTRCAT_RELID);

    for(int i = 0; i < rec[RELCAT_NO_ATTRIBUTES_INDEX].nVal; i++)
    {
        searchIndex = BlockAccess::linearSearch(ATTRCAT_RELID, ATTRCAT_ATTR_RELNAME, oldrelationname, EQ);

        if(searchIndex.block == -1 && searchIndex.slot == -1)
        {
            break;
        }

        RecBuffer attrCatBlock(searchIndex.block);
        Attribute attrRec[ATTRCAT_NO_ATTRS];

        attrCatBlock.getRecord(attrRec, searchIndex.slot);

        strcpy(attrRec[ATTRCAT_REL_NAME_INDEX].sVal, newName);

        attrCatBlock.setRecord(attrRec, searchIndex.slot);
    }

    return SUCCESS;
}

int BlockAccess::renameAttribute(char relName[ATTR_SIZE], char oldAttrName[ATTR_SIZE], char newAttrName[ATTR_SIZE])
{
    RelCacheTable::resetSearchIndex(RELCAT_RELID);

    Attribute relNameAttr;
    strcpy(relNameAttr.sVal, relName);

    RecId searchIndex = BlockAccess::linearSearch(RELCAT_RELID, RELCAT_ATTR_RELNAME, relNameAttr, EQ);
    if(searchIndex.block == -1 && searchIndex.slot == -1)
    {
        return E_RELNOTEXIST;
    }

    RelCacheTable::resetSearchIndex(ATTRCAT_RELID);

    RecId attrToRenameRecId{-1,-1};
    Attribute attrCatEntryRecord[ATTRCAT_NO_ATTRS];

    while(true)
    {
        searchIndex = BlockAccess::linearSearch(ATTRCAT_RELID, ATTRCAT_ATTR_RELNAME, relNameAttr, EQ);
        if(searchIndex.block == -1 && searchIndex.slot == -1)
        {
            break;
        }

        RecBuffer attrCatBlock(searchIndex.block);
        attrCatBlock.getRecord(attrCatEntryRecord, searchIndex.slot);

        if(strcmp(attrCatEntryRecord[ATTRCAT_ATTR_NAME_INDEX].sVal, oldAttrName) == 0)
        {
            attrToRenameRecId = searchIndex;
            // break;
        }

        if(strcmp(attrCatEntryRecord[ATTRCAT_ATTR_NAME_INDEX].sVal, newAttrName) == 0)
        {
            return E_ATTREXIST;
        }
    }

    if(attrToRenameRecId.block == -1 && attrToRenameRecId.slot == -1)
    {
        return E_ATTRNOTEXIST;
    }

    RecBuffer attrCatBlock(attrToRenameRecId.block);
    attrCatBlock.getRecord(attrCatEntryRecord, attrToRenameRecId.slot);

    strcpy(attrCatEntryRecord[ATTRCAT_ATTR_NAME_INDEX].sVal, newAttrName);

    attrCatBlock.setRecord(attrCatEntryRecord, attrToRenameRecId.slot);

    return SUCCESS;
}

// Stage 11 - BplusTree
int BlockAccess::insert(int relId, union Attribute *record)
{
    RelCatEntry relCatEntry;
    if(RelCacheTable::getRelCatEntry(relId, &relCatEntry) != SUCCESS)
    {
        return E_RELNOTEXIST;
    }

    int blockNum = relCatEntry.firstBlk;

    RecId recId;
    recId.block = -1;
    recId.slot = -1;

    int numSlots = relCatEntry.numSlotsPerBlk;
    int numAttrs = relCatEntry.numAttrs;

    int prevBlockNum = -1;

    while(blockNum != -1)
    {
        RecBuffer currBlock(blockNum);

        struct HeadInfo head;
        currBlock.getHeader(&head);

        unsigned char slotMap[head.numSlots];
        currBlock.getSlotMap(slotMap);

        for(int i = 0; i < head.numSlots; i++)
        {
            if(slotMap[i] == SLOT_UNOCCUPIED)
            {
                recId.block = blockNum;
                recId.slot = i;
                break;
            }
        }

        if(recId.block != -1 && recId.slot != -1)
        {
            break;
        }

        prevBlockNum = blockNum;
        blockNum = head.rblock;
    }

    if(recId.block == -1 && recId.slot == -1)
    {
        if(relId == RELCAT_RELID)
        {
            return E_MAXRELATIONS;
        }

        RecBuffer newBlock;
        int newBlockNum = newBlock.getBlockNum();

        if(newBlockNum == E_DISKFULL)
        {
            return newBlockNum;
        }

        recId.block = newBlockNum;
        recId.slot = 0;

        struct HeadInfo head;
        // newBlock.getHeader(&head);
        head.pblock = -1;
        head.rblock = -1;
        head.lblock = prevBlockNum;
        head.numAttrs = numAttrs;
        head.numSlots = numSlots;
        head.numEntries = 0;
        head.blockType = REC;

        newBlock.setHeader(&head);

        unsigned char slotMap[numSlots];
        for(int i = 0; i < numSlots; i++)
        {
            slotMap[i] = SLOT_UNOCCUPIED;
        }

        newBlock.setSlotMap(slotMap);

        if(prevBlockNum != -1)
        {
            RecBuffer prevBlock(prevBlockNum);
            struct HeadInfo prevHead;
            prevBlock.getHeader(&prevHead);
            prevHead.rblock = newBlockNum;
            prevBlock.setHeader(&prevHead);
        }
        else
        {
            // relCatEntry.firstBlk = newBlockNum;
            relCatEntry.firstBlk = recId.block;
            RelCacheTable::setRelCatEntry(relId, &relCatEntry);
        }

        // relCatEntry.lastBlk = newBlockNum;
        relCatEntry.lastBlk = recId.block;
        RelCacheTable::setRelCatEntry(relId, &relCatEntry);
    }

    RecBuffer newBlock(recId.block);

    newBlock.setRecord(record, recId.slot);

    unsigned char slotMap[numSlots];
    newBlock.getSlotMap(slotMap);

    slotMap[recId.slot] = SLOT_OCCUPIED;
    newBlock.setSlotMap(slotMap);

    struct HeadInfo head;
    newBlock.getHeader(&head);

    head.numEntries++;
    newBlock.setHeader(&head);

    relCatEntry.numRecs++;
    RelCacheTable::setRelCatEntry(relId, &relCatEntry);

    int flag = SUCCESS;

    for (int attrindex = 0; attrindex < numAttrs; attrindex++)
    {
        AttrCatEntry attrCatEntryBuffer;
		AttrCacheTable::getAttrCatEntry(relId, attrindex, &attrCatEntryBuffer);

        int rootBlock = attrCatEntryBuffer.rootBlock;

        if (rootBlock != -1)
        {
            int ret = BPlusTree::bPlusInsert(relId, attrCatEntryBuffer.attrName,record[attrindex], recId);

            if (ret == E_DISKFULL) {
                flag = E_INDEX_BLOCKS_RELEASED;
            }
        }
    }
    return flag;
}

// // Stage 7 - Insert implementation
// int BlockAccess::insert(int relId, union Attribute *record)
// {
//     RelCatEntry relCatEntry;
//     if(RelCacheTable::getRelCatEntry(relId, &relCatEntry) != SUCCESS)
//     {
//         return E_RELNOTEXIST;
//     }

//     int blockNum = relCatEntry.firstBlk;

//     RecId recId;
//     recId.block = -1;
//     recId.slot = -1;

//     int numSlots = relCatEntry.numSlotsPerBlk;
//     int numAttrs = relCatEntry.numAttrs;

//     int prevBlockNum = -1;

//     while(blockNum != -1)
//     {
//         RecBuffer currBlock(blockNum);

//         struct HeadInfo head;
//         currBlock.getHeader(&head);

//         unsigned char slotMap[head.numSlots];
//         currBlock.getSlotMap(slotMap);

//         for(int i = 0; i < head.numSlots; i++)
//         {
//             if(slotMap[i] == SLOT_UNOCCUPIED)
//             {
//                 recId.block = blockNum;
//                 recId.slot = i;
//                 break;
//             }
//         }

//         if(recId.block != -1 && recId.slot != -1)
//         {
//             break;
//         }

//         prevBlockNum = blockNum;
//         blockNum = head.rblock;
//     }

//     if(recId.block == -1 && recId.slot == -1)
//     {
//         if(relId == RELCAT_RELID)
//         {
//             return E_MAXRELATIONS;
//         }

//         RecBuffer newBlock;
//         int newBlockNum = newBlock.getBlockNum();

//         if(newBlockNum == E_DISKFULL)
//         {
//             return newBlockNum;
//         }

//         recId.block = newBlockNum;
//         recId.slot = 0;

//         struct HeadInfo head;
//         // newBlock.getHeader(&head);
//         head.pblock = -1;
//         head.rblock = -1;
//         head.lblock = prevBlockNum;
//         head.numAttrs = numAttrs;
//         head.numSlots = numSlots;
//         head.numEntries = 0;
//         head.blockType = REC;

//         newBlock.setHeader(&head);

//         unsigned char slotMap[numSlots];
//         for(int i = 0; i < numSlots; i++)
//         {
//             slotMap[i] = SLOT_UNOCCUPIED;
//         }

//         newBlock.setSlotMap(slotMap);

//         if(prevBlockNum != -1)
//         {
//             RecBuffer prevBlock(prevBlockNum);
//             struct HeadInfo prevHead;
//             prevBlock.getHeader(&prevHead);
//             prevHead.rblock = newBlockNum;
//             prevBlock.setHeader(&prevHead);
//         }
//         else
//         {
//             // relCatEntry.firstBlk = newBlockNum;
//             relCatEntry.firstBlk = recId.block;
//             RelCacheTable::setRelCatEntry(relId, &relCatEntry);
//         }

//         // relCatEntry.lastBlk = newBlockNum;
//         relCatEntry.lastBlk = recId.block;
//         RelCacheTable::setRelCatEntry(relId, &relCatEntry);
//     }

//     RecBuffer newBlock(recId.block);

//     newBlock.setRecord(record, recId.slot);

//     unsigned char slotMap[numSlots];
//     newBlock.getSlotMap(slotMap);

//     slotMap[recId.slot] = SLOT_OCCUPIED;
//     newBlock.setSlotMap(slotMap);

//     struct HeadInfo head;
//     newBlock.getHeader(&head);

//     head.numEntries++;
//     newBlock.setHeader(&head);

//     relCatEntry.numRecs++;
//     RelCacheTable::setRelCatEntry(relId, &relCatEntry);

//     return SUCCESS;
// }

// Stage 8 - for delete Realtion
int BlockAccess::search(int relId, Attribute *record, char *attrName, Attribute attrVal, int op)
{
    RecId recId;

    AttrCatEntry attrCatEntry;
    int ret = AttrCacheTable::getAttrCatEntry(relId, attrName, &attrCatEntry);
    if(ret != SUCCESS)
    {
        return ret;
    }

    int rootBlock = attrCatEntry.rootBlock;
    if(rootBlock == -1)
    {
        recId = BlockAccess::linearSearch(relId, attrName, attrVal, op);
        // printf("For Linear Search: ");
        // printf("Number of Comparisons: %d\n", BlockAccess::nOfComp);
    }
    else
    {
        recId = BPlusTree::bPlusSearch(relId, attrName, attrVal, op);
        // printf("For BPlusTree Search: ");
        // printf("Number of Comparisons: %d\n", BPlusTree::nOfComp);
    }

    

    if(recId.block == -1 && recId.slot == -1)
    {
        return E_NOTFOUND;
    }


    RecBuffer recBuffer(recId.block);
    recBuffer.getRecord(record, recId.slot);

    return SUCCESS;
}

// // Stage 8 - for deletion
// int BlockAccess::deleteRelation(char relName[ATTR_SIZE])
// {
//     if(strcmp(relName, RELCAT_RELNAME) == 0 || strcmp(relName, ATTRCAT_RELNAME) == 0)
//     {
//         return E_NOTPERMITTED;
//     }

//     RelCacheTable::resetSearchIndex(RELCAT_RELID);

//     Attribute relNameAttr;
//     strcpy(relNameAttr.sVal, relName);
//     // printf("Deleting relation %s from RELCAT\n", relName);
//     RecId searchIndex = BlockAccess::linearSearch(RELCAT_RELID, RELCAT_ATTR_RELNAME, relNameAttr, EQ);
//     RecId relCatRecId = searchIndex;
//     if(searchIndex.block == -1 && searchIndex.slot == -1)
//     {
//         return E_RELNOTEXIST;
//     }

//     RecBuffer relCatBlock(searchIndex.block);
//     Attribute record[RELCAT_NO_ATTRS];
//     relCatBlock.getRecord(record, searchIndex.slot);

//     int firstBlk = record[RELCAT_FIRST_BLOCK_INDEX].nVal;
//     int numAttrs = record[RELCAT_NO_ATTRIBUTES_INDEX].nVal;

//     int currBlockNum = firstBlk;
//     // printf("Going to release blocks for relation %s\n", relName);

//     while(currBlockNum != -1)
//     {

//         RecBuffer currBlock(currBlockNum);
//         struct HeadInfo currHead;
//         currBlock.getHeader(&currHead);

//         currBlockNum = currHead.rblock;

//         currBlock.releaseBlock();
//     }

//     RelCacheTable::resetSearchIndex(ATTRCAT_RELID);

//     int nAttrDeleted = 0;

//     while(true)
//     {
//         searchIndex = BlockAccess::linearSearch(ATTRCAT_RELID, RELCAT_ATTR_RELNAME, relNameAttr, EQ);
//         if(searchIndex.block == -1 && searchIndex.slot == -1)
//         {
//             // printf("No more attributes to delete for relation %s\n", relName);
//             break;
//         }
//         nAttrDeleted++;

//         RecBuffer attrCatBlock(searchIndex.block);

//         HeadInfo head;
//         attrCatBlock.getHeader(&head);

//         Attribute attrCatRec[ATTRCAT_NO_ATTRS];
//         attrCatBlock.getRecord(attrCatRec, searchIndex.slot);

//         int rootBlockNum = attrCatRec[ATTRCAT_ROOT_BLOCK_INDEX].nVal;

//         unsigned char slotMap[head.numSlots];
//         attrCatBlock.getSlotMap(slotMap);
//         slotMap[searchIndex.slot] = SLOT_UNOCCUPIED;
//         attrCatBlock.setSlotMap(slotMap);

//         head.numEntries--;
//         attrCatBlock.setHeader(&head);

//         if(head.numEntries == 0)
//         {
//             RecBuffer prevBlock(head.lblock);
//             struct HeadInfo prevHead;
//             prevBlock.getHeader(&prevHead);
//             prevHead.rblock = head.rblock;
//             prevBlock.setHeader(&prevHead);

//             if(head.rblock != INVALID_BLOCKNUM)
//             {
//                 RecBuffer nextBlock (head.rblock);

//                 HeadInfo nextHead;
//                 nextBlock.getHeader(&nextHead);

//                 nextHead.lblock = head.lblock;
//                 nextBlock.setHeader(&nextHead);
//             }
//             else
//             {
//                 RelCatEntry relCatEntry;
//                 RelCacheTable::getRelCatEntry(ATTRCAT_RELID, &relCatEntry);
                
//                 relCatEntry.lastBlk = head.lblock;
//             }

//             attrCatBlock.releaseBlock();
//         }
        
//         // printf("Deleted %d attributes from relation %s\n", nAttrDeleted, relName);
//     }

//     HeadInfo relCatHead;
//     relCatBlock.getHeader(&relCatHead);

//     relCatHead.numEntries--;
//     relCatBlock.setHeader(&relCatHead);

//     unsigned char slotMap[relCatHead.numSlots];
//     relCatBlock.getSlotMap(slotMap);
//     slotMap[relCatRecId.slot] = SLOT_UNOCCUPIED;
//     relCatBlock.setSlotMap(slotMap);

//     RelCatEntry relCatEntry;
//     RelCacheTable::getRelCatEntry(RELCAT_RELID, &relCatEntry);

//     relCatEntry.numRecs--;
//     RelCacheTable::setRelCatEntry(RELCAT_RELID, &relCatEntry);

//     RelCacheTable::getRelCatEntry(ATTRCAT_RELID, &relCatEntry);
//     relCatEntry.numRecs -= nAttrDeleted;
//     RelCacheTable::setRelCatEntry(ATTRCAT_RELID, &relCatEntry);

//     return SUCCESS;
// }

// Stage 11 - for bplustree
int BlockAccess::deleteRelation(char relName[ATTR_SIZE])
{
    if(strcmp(relName, RELCAT_RELNAME) == 0 || strcmp(relName, ATTRCAT_RELNAME) == 0)
    {
        return E_NOTPERMITTED;
    }

    RelCacheTable::resetSearchIndex(RELCAT_RELID);

    Attribute relNameAttr;
    strcpy(relNameAttr.sVal, relName);
    // printf("Deleting relation %s from RELCAT\n", relName);
    RecId searchIndex = BlockAccess::linearSearch(RELCAT_RELID, RELCAT_ATTR_RELNAME, relNameAttr, EQ);
    RecId relCatRecId = searchIndex;
    if(searchIndex.block == -1 && searchIndex.slot == -1)
    {
        return E_RELNOTEXIST;
    }

    RecBuffer relCatBlock(searchIndex.block);
    Attribute record[RELCAT_NO_ATTRS];
    relCatBlock.getRecord(record, searchIndex.slot);

    int firstBlk = record[RELCAT_FIRST_BLOCK_INDEX].nVal;
    int numAttrs = record[RELCAT_NO_ATTRIBUTES_INDEX].nVal;

    int currBlockNum = firstBlk;
    // printf("Going to release blocks for relation %s\n", relName);

    while(currBlockNum != -1)
    {

        RecBuffer currBlock(currBlockNum);
        struct HeadInfo currHead;
        currBlock.getHeader(&currHead);

        currBlockNum = currHead.rblock;

        currBlock.releaseBlock();
    }

    RelCacheTable::resetSearchIndex(ATTRCAT_RELID);

    int nAttrDeleted = 0;

    while(true)
    {
        searchIndex = BlockAccess::linearSearch(ATTRCAT_RELID, RELCAT_ATTR_RELNAME, relNameAttr, EQ);
        if(searchIndex.block == -1 && searchIndex.slot == -1)
        {
            // printf("No more attributes to delete for relation %s\n", relName);
            break;
        }
        nAttrDeleted++;

        RecBuffer attrCatBlock(searchIndex.block);

        HeadInfo head;
        attrCatBlock.getHeader(&head);

        Attribute attrCatRec[ATTRCAT_NO_ATTRS];
        attrCatBlock.getRecord(attrCatRec, searchIndex.slot);

        int rootBlockNum = attrCatRec[ATTRCAT_ROOT_BLOCK_INDEX].nVal;

        unsigned char slotMap[head.numSlots];
        attrCatBlock.getSlotMap(slotMap);
        slotMap[searchIndex.slot] = SLOT_UNOCCUPIED;
        attrCatBlock.setSlotMap(slotMap);

        head.numEntries--;
        attrCatBlock.setHeader(&head);

        if(head.numEntries == 0)
        {
            RecBuffer prevBlock(head.lblock);
            struct HeadInfo prevHead;
            prevBlock.getHeader(&prevHead);
            prevHead.rblock = head.rblock;
            prevBlock.setHeader(&prevHead);

            if(head.rblock != INVALID_BLOCKNUM)
            {
                RecBuffer nextBlock (head.rblock);

                HeadInfo nextHead;
                nextBlock.getHeader(&nextHead);

                nextHead.lblock = head.lblock;
                nextBlock.setHeader(&nextHead);
            }
            else
            {
                RelCatEntry relCatEntry;
                RelCacheTable::getRelCatEntry(ATTRCAT_RELID, &relCatEntry);
                
                relCatEntry.lastBlk = head.lblock;
                RelCacheTable::setRelCatEntry(ATTRCAT_RELID, &relCatEntry);
            }

            attrCatBlock.releaseBlock();

            RecId nextSearchIndex = RecId{head.rblock, 0};
            RelCacheTable::setSearchIndex(ATTRCAT_RELID, &nextSearchIndex);
        }
        if (rootBlockNum != -1) 
        {
            BPlusTree::bPlusDestroy(rootBlockNum);
        }
        // printf("Deleted %d attributes from relation %s\n", nAttrDeleted, relName);
    }

    HeadInfo relCatHead;
    relCatBlock.getHeader(&relCatHead);

    relCatHead.numEntries--;
    relCatBlock.setHeader(&relCatHead);

    unsigned char slotMap[relCatHead.numSlots];
    relCatBlock.getSlotMap(slotMap);
    slotMap[relCatRecId.slot] = SLOT_UNOCCUPIED;
    relCatBlock.setSlotMap(slotMap);

    RelCatEntry relCatEntry;
    RelCacheTable::getRelCatEntry(RELCAT_RELID, &relCatEntry);

    relCatEntry.numRecs--;
    RelCacheTable::setRelCatEntry(RELCAT_RELID, &relCatEntry);

    RelCacheTable::getRelCatEntry(ATTRCAT_RELID, &relCatEntry);
    relCatEntry.numRecs -= nAttrDeleted;
    RelCacheTable::setRelCatEntry(ATTRCAT_RELID, &relCatEntry);

    return SUCCESS;
}


// Stage 9 - for complete select invlolving project

int BlockAccess::project(int relId, Attribute * record)
{
    RecId prevRecId;
    int ret = RelCacheTable::getSearchIndex(relId, &prevRecId);
    if(ret != SUCCESS)
    {
        return ret;
    }
    int block, slot;
    if(prevRecId.block == -1 && prevRecId.slot == -1)
    {
        // new project operation
        RelCatEntry relCatEntry;
        ret = RelCacheTable::getRelCatEntry(relId, &relCatEntry);
        if(ret != SUCCESS)
        {
            return ret; 
        }
        block = relCatEntry.firstBlk;
        slot = 0;
    }
    else
    {
        block = prevRecId.block;
        slot = prevRecId.slot + 1;
    }

    while(block != -1)
    {
        RecBuffer currBlock(block);
        HeadInfo head;
        currBlock.getHeader(&head);
        unsigned char slotMap[head.numSlots];
        currBlock.getSlotMap(slotMap);
        if(slot >= head.numSlots)
        {
            // move to next block
            block = head.rblock;
            slot = 0;
            continue;
        }
        else if(slotMap[slot] == SLOT_UNOCCUPIED)
        {
            slot++;
            continue;
        }
        else
        {
            // occupied slot
            currBlock.getRecord(record, slot);
            RecId currRecId{block, slot};
            RelCacheTable::setSearchIndex(relId, &currRecId);
            break;
        }
    }

    if(block == -1)
    {
        return E_NOTFOUND;
    }

    RecId nextRecId{block, slot};

    RelCacheTable::setSearchIndex(relId, &nextRecId);

    RecBuffer recordBlock(block);
    recordBlock.getRecord(record, slot);

    return SUCCESS;
}