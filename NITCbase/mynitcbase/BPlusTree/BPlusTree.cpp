#include "BPlusTree.h"
#include <iostream> //for verification
#include <cstring>

int BPlusTree::nOfComp = 0;
// for convenience we define these operators for RecId and IndexId structs
// so that we can compare them easily
inline bool operator == (RecId lhs, RecId rhs) {
	return (lhs.block == rhs.block && lhs.slot == rhs.slot);
}

inline bool operator != (RecId lhs, RecId rhs) {
	return (lhs.block != rhs.block || lhs.slot != rhs.slot);
}

inline bool operator == (IndexId lhs, IndexId rhs) {
	return (lhs.block == rhs.block && lhs.index == rhs.index);
}

inline bool operator != (IndexId lhs, IndexId rhs) {
	return (lhs.block != rhs.block || lhs.index != rhs.index);
}



RecId BPlusTree::bPlusSearch(int relId, char attrName[ATTR_SIZE], Attribute attrVal, int op)
{
    IndexId searchIndex;
    int ret = AttrCacheTable::getSearchIndex(relId, attrName, &searchIndex);
    if (ret != SUCCESS) {
        // printf("Error getting search index: %d\n", ret);
        return {-1, -1}; // return invalid RecId
    }

    AttrCatEntry attrCatEnrty;
    ret = AttrCacheTable::getAttrCatEntry(relId, attrName, &attrCatEnrty);
    if (ret != SUCCESS) {
        // printf("Error getting attribute catalog entry: %d\n", ret);
        return {-1, -1}; // return invalid RecId
    }

    //printing searchIndex
    // printf("searchindex:- %d, %d\n", searchIndex.block, searchIndex.index);

    int block = -1, index = -1;
    if(searchIndex == IndexId{-1,-1})
    {
        block = attrCatEnrty.rootBlock;
        index = 0; // start from the root
        // printf("in searchIndex == IndexId{-1,-1}\nblock:%d\n", block);
        if(block == -1)
        {
            return RecId{-1,-1};
        }
    }
    else
    {
        block = searchIndex.block;
        index = searchIndex.index+1;

        IndLeaf leaf(block);

        HeadInfo leafHead;

        leaf.getHeader(&leafHead);
        // printf("in else of searchIndex == IndexId{-1,-1}\nblock:%d\n", block);
        if(index >= leafHead.numEntries)
        {
            block = leafHead.rblock;
            index = 0;

            if(block == -1)
            {
                return RecId{-1,-1};
            }
        }
    }
     /* 
    * below section is only needed when :
        * search restarts from the root block (when searchIndex is reset by caller)
        * root is not a leaf
        * If there was a valid search index, then we are already at a leaf block
        * and the test condition in the following loop will fail
    */
    while(StaticBuffer::getStaticBlockType(block) == IND_INTERNAL)
    {
        IndInternal internalBlk(block);

        HeadInfo internalHead;
        internalBlk.getHeader(&internalHead);

        InternalEntry internalEntry;

        if(op == NE || op == LT || op == LE)
        {
            internalBlk.getEntry(&internalEntry, 0);
            block = internalEntry.lChild;
        }
        else
        {
            int entryindex = 0;
            bool entryFound = false;
            while(entryindex < internalHead.numEntries)
            {
                ret = internalBlk.getEntry(&internalEntry, entryindex);
                int cmpVal = compareAttrs(internalEntry.attrVal,attrVal, attrCatEnrty.attrType);
                nOfComp++;
                if( op == EQ && cmpVal >= 0 ||
                    op == GE && cmpVal >= 0 ||
                    op == GT && cmpVal > 0)
                {
                    entryFound = true;
                    break;
                }

                entryindex++;
            }
            if(entryFound)
            {
                block = internalEntry.lChild;
            }
            else
            {
                block = internalEntry.rChild;
            }
        }
    }

    while(block != -1)
    {
        IndLeaf leafBlk(block);

        HeadInfo leafHead;
        leafBlk.getHeader(&leafHead);

        Index leafEntry;

        while(index < leafHead.numEntries)
        {
            leafBlk.getEntry(&leafEntry, index);

            int cmpVal = compareAttrs(leafEntry.attrVal, attrVal, attrCatEnrty.attrType);
            nOfComp++;
            if( (op == EQ && cmpVal == 0) ||
                (op == GE && cmpVal >= 0) ||
                (op == LE && cmpVal <= 0) ||
                (op == GT && cmpVal > 0) ||
                (op == LT && cmpVal < 0) ||
                (op == NE && cmpVal != 0)
            )
            {
                // for stage 10 exercise
                searchIndex.block = block;
                searchIndex.index = index;
                AttrCacheTable::setSearchIndex(relId, attrName, &searchIndex);
                // printf("leafentry: block:-%d, slot:-%d\n", leafEntry.block, leafEntry.slot);
                // return RecId{leafEntry.block, leafEntry.slot};
                RecId res;
                res.block = leafEntry.block;
                res.slot = leafEntry.slot;
                return res;
            }
            else if( (op == EQ || op == LE || op == LT) && cmpVal > 0)
            {
                return RecId{-1,-1};
            }

            index++;
        }

        if(op != NE)
        {
            break;
        }
        block = leafHead.rblock;
        index = 0;
    }

    return RecId{-1,-1};
}

// Stage 11
int BPlusTree::bPlusCreate(int relId, char attrName[ATTR_SIZE])
{
    if(relId == RELCAT_RELID || relId == ATTRCAT_RELID)
    {
        return E_NOTPERMITTED;
    }

    AttrCatEntry attrCatEntry;
    int ret = AttrCacheTable::getAttrCatEntry(relId, attrName, &attrCatEntry);
    if(ret != SUCCESS) return ret;

    if(attrCatEntry.rootBlock != -1)
    {
        return SUCCESS;
    }

    IndLeaf rootBlockBuffer;

    int rootBlock = rootBlockBuffer.getBlockNum();

    if(rootBlock == E_DISKFULL) return E_DISKFULL;

    attrCatEntry.rootBlock = rootBlock;
    AttrCacheTable::setAttrCatEntry(relId, attrName, &attrCatEntry);

    RelCatEntry relCatEntry;

    RelCacheTable::getRelCatEntry(relId, &relCatEntry);
    int block = relCatEntry.firstBlk;

    while(block != -1)
    {
        RecBuffer blockBuffer(block);
        unsigned char slotmap[relCatEntry.numSlotsPerBlk];
        blockBuffer.getSlotMap(slotmap);
        for(int slot = 0; slot < relCatEntry.numSlotsPerBlk; slot++)
        {
            if(slotmap[slot] == SLOT_OCCUPIED)
            {
                Attribute record[relCatEntry.numAttrs];
                blockBuffer.getRecord(record, slot);

                RecId recId = RecId{block, slot};

                ret = bPlusInsert(relId, attrName, 
                                    record[attrCatEntry.offset], recId);

                if (ret == E_DISKFULL) {
                    return E_DISKFULL;
                }
            }
        }

        HeadInfo blockHeader;
        blockBuffer.getHeader(&blockHeader);

        block = blockHeader.rblock;
    }
    return SUCCESS;
}

int BPlusTree::bPlusInsert(int relId, char attrName[ATTR_SIZE], Attribute attrVal, RecId recId)
{
    AttrCatEntry attrCatEntry;
    int ret = AttrCacheTable::getAttrCatEntry(relId, attrName, &attrCatEntry);
    if (ret != SUCCESS) return ret;

    int rootBlock = attrCatEntry.rootBlock; // rootBlock of B+ Tree 

    if (rootBlock == -1) return E_NOINDEX;

    int leafBlkNum = findLeafToInsert(rootBlock, attrVal, attrCatEntry.attrType);

    Index indexEntry;
    indexEntry.attrVal = attrVal;
    indexEntry.block = recId.block;
    indexEntry.slot = recId.slot;

    if(insertIntoLeaf(relId, attrName, leafBlkNum, indexEntry) == E_DISKFULL)
    {
        BPlusTree::bPlusDestroy(rootBlock);

        attrCatEntry.rootBlock = -1;
        AttrCacheTable::setAttrCatEntry(relId, attrName, &attrCatEntry);

        return E_DISKFULL;
    }

    return SUCCESS;
}

int BPlusTree::findLeafToInsert(int rootBlock, Attribute attrVal, int attrType) {
    int blockNum = rootBlock;

    while (StaticBuffer::getStaticBlockType(blockNum) != IND_LEAF) 
    {  
        IndInternal internalBlock (blockNum);

        HeadInfo blockHeader;
        internalBlock.getHeader(&blockHeader);

        int index = 0;
        while (index < blockHeader.numEntries)
        {
            InternalEntry entry;
            internalBlock.getEntry(&entry, index);

            if (compareAttrs(attrVal, entry.attrVal, attrType) <= 0)
                break;

            index++;
        }

        if (index == blockHeader.numEntries) 
        {
            InternalEntry entry;
            internalBlock.getEntry(&entry, blockHeader.numEntries-1);

            blockNum = entry.rChild;
        } 
        else 
        {
            InternalEntry entry;
            internalBlock.getEntry(&entry, index);

            blockNum = entry.lChild;
        }
    }

    return blockNum;
}

int BPlusTree::insertIntoLeaf(int relId, char attrName[ATTR_SIZE], int leafBlockNum, Index indexEntry)
{
    AttrCatEntry attrCatEntry;
    AttrCacheTable::getAttrCatEntry(relId, attrName, &attrCatEntry);

    IndLeaf leafBlock(leafBlockNum);

    HeadInfo blockHeader;
    leafBlock.getHeader(&blockHeader);

    Index indices[blockHeader.numEntries+1];

    bool inserted = false;
    for(int entryIndex = 0; entryIndex < blockHeader.numEntries; entryIndex++)
    {
        Index entry;
        leafBlock.getEntry(&entry, entryIndex);

        if(compareAttrs(entry.attrVal, indexEntry.attrVal, attrCatEntry.attrType) <= 0)
        {
            indices[entryIndex] = entry;
        }
        else
        {
            indices[entryIndex] = indexEntry;

            inserted = true;
            entryIndex++;
            for(; entryIndex <= blockHeader.numEntries; entryIndex++)
            {
                leafBlock.getEntry(&entry, entryIndex-1);
                indices[entryIndex] = entry;
            }
            break;
        }
    }

    if(!inserted) indices[blockHeader.numEntries] = indexEntry;

    if(blockHeader.numEntries < MAX_KEYS_LEAF)
    {
        blockHeader.numEntries++;
        leafBlock.setHeader(&blockHeader);
    
        for(int i = 0; i < blockHeader.numEntries; i++)
        {
            leafBlock.setEntry(&indices[i], i);
        }
        return SUCCESS;
    }

    int newRightBlk = splitLeaf(leafBlockNum, indices);

    if(newRightBlk < 0) return E_DISKFULL;

    if(blockHeader.pblock != -1)
    {
        InternalEntry middleEntry;
        middleEntry.attrVal = indices[MIDDLE_INDEX_LEAF].attrVal;
        middleEntry.lChild = leafBlockNum;
        middleEntry.rChild = newRightBlk;

        return insertIntoInternal(relId, attrName, blockHeader.pblock, middleEntry);
    }
    else
    {
        if(createNewRoot(relId, attrName, indices[MIDDLE_INDEX_LEAF].attrVal, 
                            leafBlockNum, newRightBlk) == E_DISKFULL)
            return E_DISKFULL;
    }

    return SUCCESS;    
}

int BPlusTree::splitLeaf(int leafBlockNum, Index indices[])
{
    IndLeaf rightBlk;

    IndLeaf leftBlk(leafBlockNum);

    int rightBlkNum = rightBlk.getBlockNum();
    int leftBlkNum = leftBlk.getBlockNum();

    if (rightBlkNum == E_DISKFULL) 
    {
        
        return E_DISKFULL;
    }

    HeadInfo leftBlkHeader, rightBlkHeader;
    leftBlk.getHeader(&leftBlkHeader);
    rightBlk.getHeader(&rightBlkHeader);

    rightBlkHeader.blockType = leftBlkHeader.blockType;
    rightBlkHeader.numEntries = (MAX_KEYS_LEAF + 1) / 2;
    rightBlkHeader.pblock = leftBlkHeader.pblock, 
    rightBlkHeader.lblock = leftBlkNum, 
    rightBlkHeader.rblock = leftBlkHeader.rblock;

    rightBlk.setHeader(&rightBlkHeader);

    leftBlkHeader.numEntries = (MAX_KEYS_LEAF+1)/2;
    leftBlkHeader.rblock = rightBlkNum;

    leftBlk.setHeader(&leftBlkHeader);

    for(int i = 0; i <= MIDDLE_INDEX_LEAF; i++)
    {
        leftBlk.setEntry(&indices[i], i);
        rightBlk.setEntry(&indices[i + MIDDLE_INDEX_LEAF + 1], i);
    }

    return rightBlkNum;
}

int BPlusTree::insertIntoInternal(int relId, char attrName[ATTR_SIZE], 
                                    int intBlockNum, InternalEntry intEntry)
{
    AttrCatEntry attrCatEntry;
    AttrCacheTable::getAttrCatEntry(relId, attrName, &attrCatEntry);

    IndInternal internalBlock (intBlockNum);

    HeadInfo blockHeader;
    internalBlock.getHeader(&blockHeader);

    InternalEntry internalEntries[blockHeader.numEntries + 1];

    int insertedIndex = -1;
    for (int entryindex = 0; entryindex < blockHeader.numEntries; entryindex++)
    {
        InternalEntry internalBlockEntry;
        internalBlock.getEntry(&internalBlockEntry, entryindex);

        if (compareAttrs(internalBlockEntry.attrVal, intEntry.attrVal, attrCatEntry.attrType) <= 0)
        {
            internalEntries[entryindex] = internalBlockEntry;
        }
        else 
        {
            internalEntries[entryindex] = intEntry;
            insertedIndex = entryindex;

            // // setting the following entry's lChild to the rChild of this entry
            // internalBlock.getEntry(&internalBlockEntry, entryindex+1);
            // internalBlockEntry.lChild = intEntry.rChild;

            for (entryindex++; entryindex <= blockHeader.numEntries; entryindex++)
            {
                internalBlock.getEntry(&internalBlockEntry, entryindex-1);
                internalEntries[entryindex] = internalBlockEntry;
            }

            break;
        }
    }

    if(insertedIndex == -1)
    {
        internalEntries[blockHeader.numEntries] = intEntry;
        insertedIndex = blockHeader.numEntries;
    }

    if(insertedIndex > 0)
    {
        internalEntries[insertedIndex - 1].rChild = intEntry.lChild;
    }

    if(insertedIndex < blockHeader.numEntries)
    {
        internalEntries[insertedIndex+1].lChild = intEntry.rChild;
    }

    if(blockHeader.numEntries < MAX_KEYS_INTERNAL)
    {
        blockHeader.numEntries++;
        internalBlock.setHeader(&blockHeader);

        for(int i = 0; i < blockHeader.numEntries; i++)
        {
            internalBlock.setEntry(&internalEntries[i], i);
        }

        return SUCCESS;
    }

    int newRightBlk = splitInternal(intBlockNum, internalEntries);
    if(newRightBlk == E_DISKFULL)
    {
        BPlusTree::bPlusDestroy(intEntry.rChild);
        return E_DISKFULL;
    }

    if(blockHeader.pblock != -1)
    {
        InternalEntry middleEntry;
        middleEntry.lChild = intBlockNum, middleEntry.rChild = newRightBlk;

        middleEntry.attrVal = internalEntries[MIDDLE_INDEX_INTERNAL].attrVal;

        return insertIntoInternal(relId, attrName, blockHeader.pblock, middleEntry);
    }
    else
    {
        return createNewRoot(relId, attrName, internalEntries[MIDDLE_INDEX_INTERNAL].attrVal, intBlockNum, newRightBlk);
    }
    return SUCCESS;
}                  

int BPlusTree::splitInternal(int intBlockNum, InternalEntry internalEntries[])
{
    IndInternal rightBlock;

    IndInternal leftBlock(intBlockNum);

    int leftBlockNum = leftBlock.getBlockNum();
    int rightBlockNum = rightBlock.getBlockNum();

    if(rightBlockNum == E_DISKFULL)
    {
        return E_DISKFULL;
    }

    HeadInfo leftBlockHeader, rightBlockHeader;
    leftBlock.getHeader(&leftBlockHeader);
    rightBlock.getHeader(&rightBlockHeader);

    rightBlockHeader.numEntries = MAX_KEYS_INTERNAL / 2;
    rightBlockHeader.pblock = leftBlockHeader.pblock;

    rightBlock.setHeader(&rightBlockHeader);

    leftBlockHeader.numEntries = MAX_KEYS_INTERNAL / 2;
    leftBlockHeader.rblock = rightBlockNum;

    leftBlock.setHeader(&leftBlockHeader);

    for (int entryindex = 0; entryindex < MIDDLE_INDEX_INTERNAL; entryindex++)
    {
        leftBlock.setEntry(&internalEntries[entryindex], entryindex);
        rightBlock.setEntry(&internalEntries[entryindex + MIDDLE_INDEX_INTERNAL + 1], entryindex);
    }

    int type = StaticBuffer::getStaticBlockType(internalEntries[0].lChild);

    BlockBuffer blockBuffer (internalEntries[MIDDLE_INDEX_INTERNAL+1].lChild);

    HeadInfo blockHeader;
    blockBuffer.getHeader(&blockHeader);

    blockHeader.pblock = rightBlockNum;
    blockBuffer.setHeader(&blockHeader);

    for (int entryindex = 0; entryindex < MIDDLE_INDEX_INTERNAL; entryindex++)
    {
        BlockBuffer blockbuffer (internalEntries[entryindex + MIDDLE_INDEX_INTERNAL+1].rChild);

        blockbuffer.getHeader(&blockHeader);

        blockHeader.pblock = rightBlockNum;
        blockbuffer.setHeader(&blockHeader);
    }

    return rightBlockNum; 
}

int BPlusTree::createNewRoot(int relId, char attrName[ATTR_SIZE], Attribute attrVal, int lChild, int rChild)
{
    AttrCatEntry attrCatEntry;
    AttrCacheTable::getAttrCatEntry(relId, attrName, &attrCatEntry);

    IndInternal newRootBlock;

    int newRootBlkNum = newRootBlock.getBlockNum();

    if (newRootBlkNum == E_DISKFULL) 
    {
        BPlusTree::bPlusDestroy(rChild);
        return E_DISKFULL;
    }

    HeadInfo blockHeader;
    newRootBlock.getHeader(&blockHeader);

    blockHeader.numEntries = 1;
    newRootBlock.setHeader(&blockHeader);

    InternalEntry internalEntry;
    internalEntry.lChild = lChild;
    internalEntry.rChild = rChild;
    internalEntry.attrVal = attrVal;

    newRootBlock.setEntry(&internalEntry, 0);

    BlockBuffer leftChildBlock (lChild);
    BlockBuffer rightChildBlock (rChild);

    HeadInfo leftChildHeader, rightChildHeader;
    leftChildBlock.getHeader(&leftChildHeader);
    rightChildBlock.getHeader(&rightChildHeader);

    leftChildHeader.pblock = newRootBlkNum;
    rightChildHeader.pblock = newRootBlkNum;

    leftChildBlock.setHeader(&leftChildHeader);
    rightChildBlock.setHeader(&rightChildHeader);

    attrCatEntry.rootBlock = newRootBlkNum;
    AttrCacheTable::setAttrCatEntry(relId, attrName,  &attrCatEntry);

    return SUCCESS;
}

int BPlusTree::bPlusDestroy(int rootBlockNum)
{
    if(rootBlockNum < 0 || rootBlockNum >= DISK_BLOCKS)
        return E_OUTOFBOUND;

    int type = StaticBuffer::getStaticBlockType(rootBlockNum); // type of block using StaticBuffer::getStaticBlockType() 

    if(type == IND_LEAF) 
    {
        // declare an instance of IndLeaf for rootBlockNum using appropriate constructor
        IndLeaf leafBlock (rootBlockNum);

        // release the block using BlockBuffer::releaseBlock().
        leafBlock.releaseBlock();

        return SUCCESS;

    } 

    else if (type == IND_INTERNAL) 
    {
        IndInternal internalBlock (rootBlockNum);

        HeadInfo blockHeader;
        internalBlock.getHeader(&blockHeader);

        InternalEntry blockEntry;
        internalBlock.getEntry (&blockEntry, 0);

        BPlusTree::bPlusDestroy(blockEntry.lChild);

        for (int entry = 0; entry < blockHeader.numEntries; entry++) {
            internalBlock.getEntry (&blockEntry, entry);
            BPlusTree::bPlusDestroy(blockEntry.rChild);
        }

        internalBlock.releaseBlock();

        return SUCCESS;
    }
    else
    {
        return E_INVALIDBLOCK;
    }
}

// #include "BPlusTree.h"
// #include <cstring>
// #include <cstdio>
// #include <cstdlib>

// int BPlusTree::nOfComp = 0;

// RecId BPlusTree::bPlusSearch(int relId, char attrName[ATTR_SIZE], Attribute attrVal, int op)
// {
//     IndexId searchIndex;
//     AttrCatEntry attrCatEntry;
//     int ret = AttrCacheTable::getSearchIndex(relId, attrName, &searchIndex);
//     if (ret != SUCCESS)
//     {
//         printf("Search index not available\n");
//         exit(FAILURE);
//     }
//     ret = AttrCacheTable::getAttrCatEntry(relId, attrName, &attrCatEntry);
//     if (ret != SUCCESS)
//     {
//         printf("Cannot get the Attribute Cache Entry.\n");
//         exit(FAILURE);
//     }
//     int block = -1, index = -1;
//     if (searchIndex.block == -1 && searchIndex.index == -1)
//     {
//         // search is done for the first time
//         block = attrCatEntry.rootBlock;
//         index = 0;

//         if (block == -1)
//         {
//             return RecId{-1, -1};
//         }
//     }
//     else
//     {
//         block = searchIndex.block;
//         index = searchIndex.index + 1;

//         IndLeaf leaf(block);
//         HeadInfo leafHead;
//         leaf.getHeader(&leafHead);

//         if (index >= leafHead.numEntries)
//         {
//             // traversing to the next block
//             block = leafHead.rblock;
//             index = 0;

//             if (block == -1)
//             {
//                 return RecId{-1, -1};
//             }
//         }
//     }

//     while (StaticBuffer::getStaticBlockType(block) == IND_INTERNAL)
//     {
//         IndInternal internalBlock(block);

//         HeadInfo intHead;
//         internalBlock.getHeader(&intHead);

//         InternalEntry intEntry;
//         // moving the pointer
//         if (op == NE || op == LT || op == LE)
//         {
//             // for the three cases, we have to move left
//             internalBlock.getEntry(&intEntry, 0);
//             block = intEntry.lChild;
//         }
//         else
//         {
//             int entryIndex = 0;
//             while (entryIndex < intHead.numEntries)
//             {
//                 ret = internalBlock.getEntry(&intEntry, entryIndex);
//                 int cmpVal = compareAttrs(intEntry.attrVal, attrVal, attrCatEntry.attrType);
//                 BPlusTree::nOfComp++;
//                 if ((op == EQ && cmpVal >= 0) || (op == GE && cmpVal >= 0) || (op == GT && cmpVal > 0))
//                 {
//                     break;
//                 }
//                 entryIndex++;
//             }

//             if (entryIndex < intHead.numEntries)
//             {
//                 block = intEntry.lChild;
//             }
//             else
//             {
//                 block = intEntry.rChild;
//             }
//         }
//     }
//     // now in the leaf index block, find the first leaf index entry that satisfies our condition
//     while (block != -1)
//     {
//         // printf("%d\n", block);
//         IndLeaf leafBlk(block);
//         HeadInfo leafHead;
//         leafBlk.getHeader(&leafHead);

//         Index leafEntry;
//         while (index < leafHead.numEntries)
//         {
//             leafBlk.getEntry(&leafEntry, index);
//             int cmpVal = compareAttrs(leafEntry.attrVal, attrVal, attrCatEntry.attrType);
//             BPlusTree::nOfComp++;
//             if ((op == EQ && cmpVal == 0) || (op == LE && cmpVal <= 0) ||
//                 (op == LT && cmpVal < 0) || (op == GT && cmpVal > 0) || (op == GE && cmpVal >= 0) || (op == NE && cmpVal != 0))
//             {
//                 searchIndex.block = block;
//                 searchIndex.index = index;
//                 AttrCacheTable::setSearchIndex(relId, attrName, &searchIndex);
//                 return RecId{leafEntry.block, leafEntry.slot};
//             }
//             else if ((op == EQ || op == LE || op == LT) && cmpVal > 0)
//             {
//                 // future entries will not satisfy EQ, LE, LT
//                 return RecId{-1, -1};
//             }

//             ++index;
//         }

//         if (op != NE)
//         {
//             break;
//         }

//         block = leafHead.rblock;
//         index = 0;
//     };
//     return RecId{-1, -1};
// }

// // Initializaes new rootBlock of type Internal Nodes and sets up Lchild, RChild, along with the attrVal

// /*

//     Updates the header of the newRoot such that numOfEntries = 1
//     Updates the InternalEntry with lChild, rChild and the attrVal
//     Sets the entry at the 0th Index
// */
// int BPlusTree::createNewRoot(int relId, char attrName[ATTR_SIZE], Attribute attrVal, int lChild, int rChild)
// {

//     AttrCatEntry attrCatEntry;
//     AttrCacheTable::getAttrCatEntry(relId, attrName, &attrCatEntry);

//     IndInternal newRootBlock;

//     int newRootBlockNum = newRootBlock.getBlockNum();

//     if (newRootBlockNum == E_DISKFULL)
//     {
//         BPlusTree::bPlusDestroy(rChild);
//         return E_DISKFULL;
//     }

//     HeadInfo blockHeader;
//     newRootBlock.getHeader(&blockHeader);

//     blockHeader.numEntries = 1;
//     newRootBlock.setHeader(&blockHeader);

//     InternalEntry internalEntry;

//     internalEntry.lChild = lChild;
//     internalEntry.rChild = rChild;
//     internalEntry.attrVal = attrVal;

//     newRootBlock.setEntry(&internalEntry, 0);

//     BlockBuffer leftChildBlock(lChild);
//     BlockBuffer rightChildBlock(rChild);

//     HeadInfo leftChildHeader, rightChildHeader;
//     leftChildBlock.getHeader(&leftChildHeader);
//     rightChildBlock.getHeader(&rightChildHeader);

//     leftChildHeader.pblock = newRootBlockNum;
//     rightChildHeader.pblock = newRootBlockNum;

//     leftChildBlock.setHeader(&leftChildHeader);
//     rightChildBlock.setHeader(&rightChildHeader);

//     // setting up the rootBlockNum in the attribute catalog entry of the relation
//     attrCatEntry.rootBlock = newRootBlockNum;
//     AttrCacheTable::setAttrCatEntry(relId, attrName, &attrCatEntry);

//     return SUCCESS;
// }

// // Converts the existing leaf block into left Leaf and creates a right Leaf Block
// /*
//     Creates the rightBlock using constructor 1
//     updates the header values for the the two blocks
//     Inserts the first 32 values in leftBlock and the rest in the rightBlock
// */

// int BPlusTree::splitLeaf(int leafBlockNum, Index indices[])
// {
//     IndLeaf rightBlock;

//     // declaring the existing leafBlockNum as left leaf block
//     IndLeaf leftBlock(leafBlockNum);

//     int rightBlockNum = rightBlock.getBlockNum();
//     int leftBlockNum = leftBlock.getBlockNum();

//     if (rightBlockNum == E_DISKFULL)
//     {
//         return E_DISKFULL;
//     }

//     HeadInfo leftBlockHeader, rightBlockHeader;
//     leftBlock.getHeader(&leftBlockHeader);
//     rightBlock.getHeader(&rightBlockHeader);

//     // set rightBlkHeader with the following values
//     // - number of entries = (MAX_KEYS_LEAF+1)/2 = 32,
//     // - pblock = pblock of leftBlk
//     // - lblock = leftBlkNum
//     // - rblock = rblock of leftBlk

//     // set leftBlkHeader with the following values
//     // - number of entries = (MAX_KEYS_LEAF+1)/2 = 32
//     // - rblock = rightBlkNum
//     // and update the header of leftBlk using BlockBuffer::setHeader() */

//     rightBlockHeader.blockType = leftBlockHeader.blockType;
//     rightBlockHeader.numEntries = (MAX_KEYS_LEAF + 1) / 2;
//     rightBlockHeader.pblock = leftBlockHeader.pblock;
//     rightBlockHeader.lblock = leftBlockNum;
//     rightBlockHeader.rblock = leftBlockHeader.rblock;
//     rightBlock.setHeader(&rightBlockHeader);

//     leftBlockHeader.numEntries = (MAX_KEYS_LEAF + 1) / 2;
//     leftBlockHeader.rblock = rightBlockNum;

//     leftBlock.setHeader(&leftBlockHeader);

//     for (int entry = 0; entry <= MIDDLE_INDEX_LEAF; entry++)
//     {
//         leftBlock.setEntry(&indices[entry], entry);
//         rightBlock.setEntry(&indices[entry + MIDDLE_INDEX_LEAF + 1], entry);
//     }

//     return rightBlockNum;
// }

// int BPlusTree::insertIntoLeaf(int relId, char attrName[ATTR_SIZE], int leafBlockNum, Index indexEntry)
// {
//     AttrCatEntry attrCatEntry;
//     AttrCacheTable::getAttrCatEntry(relId, attrName, &attrCatEntry);
//     IndLeaf leafBlock(leafBlockNum);
//     HeadInfo blockHeader;

//     leafBlock.getHeader(&blockHeader);

//     // existing indices + new index to insert

//     /*
//         Seg Fault
//     */
//     Index indices[blockHeader.numEntries + 1];

//     bool inserted = false;
//     for (int entryindex = 0; entryindex < blockHeader.numEntries; entryindex++)
//     {
//         Index entry;
//         leafBlock.getEntry(&entry, entryindex);

//         if (compareAttrs(entry.attrVal, indexEntry.attrVal, attrCatEntry.attrType) <= 0)
//         {
//             indices[entryindex] = entry;
//         }
//         else
//         {
//             indices[entryindex] = indexEntry;
//             inserted = true;

//             for (entryindex++; entryindex <= blockHeader.numEntries; entryindex++)
//             {
//                 leafBlock.getEntry(&entry, entryindex - 1);
//                 indices[entryindex] = entry;
//             }
//             break;
//         }
//     }

//     // insert at the end if not inserted already
//     if (!inserted)
//         indices[blockHeader.numEntries] = indexEntry;

//     // leaf block has not reached the max limit
//     if (blockHeader.numEntries < MAX_KEYS_LEAF)
//     {
//         blockHeader.numEntries++;
//         leafBlock.setHeader(&blockHeader);

//         for (int i = 0; i < blockHeader.numEntries; i++)
//         {
//             leafBlock.setEntry(&indices[i], i);
//         }

//         return SUCCESS;
//     }
//     // if exceeded the max capacity

//     int newRightBlock = splitLeaf(leafBlockNum, indices);

//     if (newRightBlock == E_DISKFULL)
//         return E_DISKFULL;

//     if (blockHeader.pblock != -1)
//     {

//         // insert the middle value to the internal block

//         InternalEntry middleEntry;
//         middleEntry.attrVal = indices[MIDDLE_INDEX_LEAF].attrVal;
//         middleEntry.lChild = leafBlockNum;
//         middleEntry.rChild = newRightBlock;

//         return insertIntoInternal(relId, attrName, blockHeader.pblock, middleEntry);
//     }
//     else
//     {

//         // create a new root block
//         if (createNewRoot(relId, attrName, indices[MIDDLE_INDEX_LEAF].attrVal, leafBlockNum, newRightBlock) == E_DISKFULL)
//         {
//             return E_DISKFULL;
//         }
//     }

//     return SUCCESS;
// }

// int BPlusTree::insertIntoInternal(int relId, char attrName[ATTR_SIZE], int intBlockNum, InternalEntry intEntry)
// {

//     int ret;
//     AttrCatEntry attrCatEntry;
//     AttrCacheTable::getAttrCatEntry(relId, attrName, &attrCatEntry);

//     IndInternal internalBlock(intBlockNum);

//     HeadInfo blockHeader;
//     internalBlock.getHeader(&blockHeader);

//     InternalEntry internalEntries[blockHeader.numEntries + 1];

//     int inserted = false;
//     int entryIndex = 0;
//     for (int entry = 0; entry < blockHeader.numEntries; entry++)
//     {
//         InternalEntry internalEntry;
//         internalBlock.getEntry(&internalEntry, entry);

//         if (compareAttrs(intEntry.attrVal, internalEntry.attrVal, attrCatEntry.attrType) >= 0)
//         {
//             internalEntries[entryIndex++] = internalEntry;
//         }
//         else if (!inserted)
//         {
//             // updating the next internalEntry's LChild
//             internalEntry.lChild = intEntry.rChild;
//             internalEntries[entryIndex++] = intEntry;
//             internalEntries[entryIndex++] = internalEntry;
//             inserted = true;
//         }
//         else
//             internalEntries[entryIndex++] = internalEntry;
//     }

//     if (!inserted)
//         internalEntries[blockHeader.numEntries] = intEntry;

//     // internal index Blocks has not reached max limit

//     if (blockHeader.numEntries < MAX_KEYS_INTERNAL)
//     {
//         blockHeader.numEntries++;
//         internalBlock.setHeader(&blockHeader);

//         for (int i = 0; i < blockHeader.numEntries; i++)
//         {
//             internalBlock.setEntry(&internalEntries[i], i);
//         }
//         return SUCCESS;
//     }

//     // we have reached the limit

//     // creating a new right block and keeping the existing as the left
//     int newRightBlock = splitInternal(intBlockNum, internalEntries);

//     if (newRightBlock == E_DISKFULL)
//     {
//         bPlusDestroy(intEntry.rChild);
//         return E_DISKFULL;
//     }

//     if (blockHeader.pblock != -1)
//     {
//         // insert the middle value from the internalEntries into the parent block

//         InternalEntry parentInternalEntry;
//         parentInternalEntry.attrVal = internalEntries[MIDDLE_INDEX_INTERNAL].attrVal;
//         parentInternalEntry.lChild = intBlockNum;
//         parentInternalEntry.rChild = newRightBlock;

//         ret = insertIntoInternal(relId, attrName, blockHeader.pblock, parentInternalEntry);

//         if (ret != SUCCESS)
//             return ret;
//     }
//     else
//     {
//         // the curent block was the root block and is now split, a new internal index
//         // block needs to be allocated and made the root of the tree

//         ret = createNewRoot(relId, attrName, internalEntries[MIDDLE_INDEX_INTERNAL].attrVal, intBlockNum, newRightBlock);
//         if (ret != SUCCESS)
//             return ret;
//     }
//     return SUCCESS;
// }

// int BPlusTree::splitInternal(int intBlockNum, InternalEntry internalEntries[])
// {
//     IndInternal rightBlock;
//     IndInternal leftBlock(intBlockNum);

//     int rightBlockNum = rightBlock.getBlockNum();
//     int leftBlockNum = leftBlock.getBlockNum();

//     if (rightBlockNum == E_DISKFULL)
//     {
//         return E_DISKFULL;
//     }

//     HeadInfo leftBlockHeader, rightBlockHeader;

//     rightBlock.getHeader(&rightBlockHeader);
//     leftBlock.getHeader(&leftBlockHeader);

//     rightBlockHeader.numEntries = (MAX_KEYS_INTERNAL) / 2;
//     rightBlockHeader.pblock = leftBlockHeader.pblock;
//     rightBlock.setHeader(&rightBlockHeader);

//     leftBlockHeader.numEntries = (MAX_KEYS_INTERNAL) / 2;
//     leftBlockHeader.rblock = rightBlockNum;
//     leftBlock.setHeader(&leftBlockHeader);

//     // inserting the internal entries

//     for (int i = 0; i < MIDDLE_INDEX_INTERNAL; i++)
//     {
//         leftBlock.setEntry(&internalEntries[i], i);
//         rightBlock.setEntry(&internalEntries[i + MIDDLE_INDEX_INTERNAL + 1], i);
//     }

//     // Reassigning parents form the left Child to the right child

//     int type = StaticBuffer::getStaticBlockType(internalEntries[0].lChild);

//     // updating the parent block of the entries of right Block
//     BlockBuffer blockBuffer(internalEntries[MIDDLE_INDEX_INTERNAL + 1].lChild);

//     HeadInfo blockHeader;
//     blockBuffer.getHeader(&blockHeader);

//     blockHeader.pblock = rightBlockNum;
//     blockBuffer.setHeader(&blockHeader);

//     for (int i = 0; i < MIDDLE_INDEX_INTERNAL; i++)
//     {
//         BlockBuffer blockBuffer(internalEntries[i + MIDDLE_INDEX_INTERNAL + 1].rChild);

//         blockBuffer.getHeader(&blockHeader);
//         blockHeader.pblock = rightBlockNum;
//         blockBuffer.setHeader(&blockHeader);
//     }

//     return rightBlockNum;
// }
// int BPlusTree::findLeafToInsert(int rootBlock, Attribute attrVal, int attrType)
// {
//     int blockNum = rootBlock;

//     while (StaticBuffer::getStaticBlockType(blockNum) != IND_LEAF)
//     {
//         IndInternal internalBlock(blockNum);

//         HeadInfo blockHeader;
//         internalBlock.getHeader(&blockHeader);

//         // iterate through all the entires to find the first entry whose attribute
//         // value >= attrVal

//         int index = 0;
//         while (index < blockHeader.numEntries)
//         {
//             InternalEntry entry;
//             internalBlock.getEntry(&entry, index);
//             if (compareAttrs(attrVal, entry.attrVal, attrType) <= 0)
//                 break;

//             index++;
//         }

//         if (index == blockHeader.numEntries)
//         {

//             InternalEntry entry;
//             internalBlock.getEntry(&entry, blockHeader.numEntries - 1);
//             blockNum = entry.rChild;
//         }
//         // left child of block that satisfied
//         else
//         {
//             InternalEntry entry;
//             internalBlock.getEntry(&entry, index);
//             blockNum = entry.lChild;
//         }
//     }
//     return blockNum;
// }

// int BPlusTree::bPlusCreate(int relId, char attrName[ATTR_SIZE])
// {
//     int ret;
//     if (relId == RELCAT_RELID || relId == ATTRCAT_RELID)
//         return E_NOTPERMITTED;
//     AttrCatEntry attrCatEntry;
//     ret = AttrCacheTable::getAttrCatEntry(relId, attrName, &attrCatEntry);
//     if (ret != SUCCESS)
//         return ret;

//     // root Block already exists

//     if (attrCatEntry.rootBlock != -1)
//     {
//         return SUCCESS;
//     }

//     // get a free leaf block using constructor 1
//     // root block is a leaf block
//     IndLeaf rootBlockBuf;
//     int rootBlock = rootBlockBuf.getBlockNum();

//     if (rootBlock == E_DISKFULL)
//     {
//         return E_DISKFULL;
//     }

//     attrCatEntry.rootBlock = rootBlock;
//     ret = AttrCacheTable::setAttrCatEntry(relId, attrName, &attrCatEntry);

//     RelCatEntry relCatEntry;
//     RelCacheTable::getRelCatEntry(relId, &relCatEntry);
//     int block = relCatEntry.firstBlk;

//     // Traverse all the blocks in the relation and insert them one by one into B+ tree
//     while (block != -1)
//     {
//         RecBuffer recBuf(block);

//         unsigned char slotMap[relCatEntry.numSlotsPerBlk];
//         recBuf.getSlotMap(slotMap);

//         for (int slot = 0; slot < relCatEntry.numSlotsPerBlk; slot++)
//         {
//             if (slotMap[slot] == SLOT_OCCUPIED)
//             {
//                 Attribute record[relCatEntry.numAttrs];
//                 recBuf.getRecord(record, slot);
//                 RecId recId{block, slot};
//                 ret = BPlusTree::bPlusInsert(relId, attrName, record[attrCatEntry.offset], recId);
//                 if (ret == E_DISKFULL)
//                     return E_DISKFULL;
//             }
//         }
//         HeadInfo head;
//         recBuf.getHeader(&head);
//         block = head.rblock;
//     }
//     printf("Done\n");
//     return SUCCESS;
// }

// int BPlusTree::bPlusInsert(int relId, char attrName[ATTR_SIZE], Attribute attrVal, RecId recId)
// {
//     AttrCatEntry attrCatEntry;
//     int ret = AttrCacheTable::getAttrCatEntry(relId, attrName, &attrCatEntry);
//     if (ret != SUCCESS)
//     {
//         printf("Could not fetch the Attribute Catalog Record\n");
//         return ret;
//     }

//     int rootBlock = attrCatEntry.rootBlock;

//     if (rootBlock == -1)
//         return E_NOINDEX;

//     // find the leaf block to which insertion is to be done

//     int leafBlkNum = findLeafToInsert(rootBlock, attrVal, attrCatEntry.attrType);

//     // insertion to the leaf block at the blockNum

//     Index indexEntry;
//     indexEntry.attrVal = attrVal;
//     indexEntry.block = recId.block;
//     indexEntry.slot = recId.slot;

//     if (insertIntoLeaf(relId, attrName, leafBlkNum, indexEntry) == E_DISKFULL)
//     {
//         BPlusTree::bPlusDestroy(rootBlock);

//         attrCatEntry.rootBlock = -1;
//         AttrCacheTable::setAttrCatEntry(relId, attrName, &attrCatEntry);
//         return E_DISKFULL;
//     }
//     return SUCCESS;
// }

// int BPlusTree::bPlusDestroy(int rootBlockNum)
// {
//     if (rootBlockNum < 0 || rootBlockNum >= DISK_BLOCKS)
//     {
//         return E_OUTOFBOUND;
//     }

//     int type = StaticBuffer::getStaticBlockType(rootBlockNum);

//     if (type == IND_LEAF)
//     {
//         IndLeaf leafBlock(rootBlockNum);
//         leafBlock.releaseBlock();
//         return SUCCESS;
//     }

//     else if (type == IND_INTERNAL)
//     {

//         IndInternal internalBlock(rootBlockNum);

//         HeadInfo blockHeader;
//         internalBlock.getHeader(&blockHeader);

//         InternalEntry blockEntry;
//         internalBlock.getEntry(&blockEntry, 0);

//         BPlusTree::bPlusDestroy(blockEntry.lChild);

//         for (int entry = 0; entry < blockHeader.numEntries; entry++)
//         {
//             internalBlock.getEntry(&blockEntry, entry);
//             BPlusTree::bPlusDestroy(blockEntry.rChild);
//         }

//         internalBlock.releaseBlock();

//         return SUCCESS;
//     }
//     else
//     {
//         return E_INVALIDBLOCK;
//     }
// }