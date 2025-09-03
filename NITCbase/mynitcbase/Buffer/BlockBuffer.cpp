// // // // Stage 2 - Buffer Layer

// // // int BlockBuffer::getHeader(struct HeadInfo *head)
// // // {
// // //     unsigned char buffer[BLOCK_SIZE];
// // //     Disk::readBlock(buffer, this->blockNum);
// // //     memcpy(&head->numSlots, buffer+24,4);
// // //     memcpy(&head->numEntries, buffer+16,4);
// // //     memcpy(&head->numAttrs, buffer+20,4);
// // //     memcpy(&head->rblock, buffer+12,4);
// // //     memcpy(&head->lblock, buffer+8,4);

// // //     return SUCCESS;
// // // }

// // // int RecBuffer::getRecord(union Attribute *rec, int slotNum)
// // // {
// // //     struct HeadInfo head;
// // //     // printf("yalla1\n");
// // //     if (BlockBuffer::getHeader(&head) != SUCCESS) {
// // //     // getHeader(&head);
// // //         return E_INVALIDBLOCK;
// // //     }
// // //     // printf("yalla2\n");
// // //     int attrCount = head.numAttrs;
// // //     int slotCount = head.numSlots;
    
// // //     unsigned char buffer[BLOCK_SIZE];
// // //     Disk::readBlock(buffer, this->blockNum);
// // //     // printf("yalla3\n");
// // //     int recordSize = attrCount * ATTR_SIZE;

// // //     int offset = HEADER_SIZE + slotCount + (recordSize * slotNum);

// // //     unsigned char *slotPointer = buffer + offset;

// // //     memcpy(rec, slotPointer, recordSize);

// // //     return SUCCESS;
// // // }

// // // // Stage 2 exercise 2
// // // int RecBuffer::setRecord(union Attribute *rec, int slotNum)
// // // {
// // //     struct HeadInfo head;

// // //     if(BlockBuffer::getHeader(&head) != SUCCESS)
// // //     {
// // //         return E_INVALIDBLOCK;
// // //     }

// // //     int attrCount = head.numAttrs;
// // //     int slotCount = head.numSlots;

// // //     unsigned char buffer[BLOCK_SIZE];
// // //     Disk::readBlock(buffer, this->blockNum);
// // //     // printf("yalla3\n");
// // //     int recordSize = attrCount * ATTR_SIZE;

// // //     int offset = HEADER_SIZE + slotCount + (recordSize * slotNum);

// // //     unsigned char *slotPointer = buffer + offset;

// // //     memcpy(slotPointer, rec, recordSize);

// // //     Disk::writeBlock(buffer, this->blockNum);

// // //     return SUCCESS;
// // // }


// // // // Stage 3 - BufferLayer

// // // int BlockBuffer::getHeader(struct HeadInfo *head)
// // // {
// // //     unsigned char *bufferPtr;

// // //     int ret = loadBlockAndGetBufferPtr(&bufferPtr);
// // //     if(ret != SUCCESS) {
// // //         return ret;
// // //     }

// // //     // unsigned char buffer[BLOCK_SIZE];
// // //     // Disk::readBlock(bufferPtr, this->blockNum);

// // //     memcpy(&head->numSlots, bufferPtr+24, 4);
// // //     memcpy(&head->numEntries, bufferPtr+16, 4);
// // //     memcpy(&head->numAttrs, bufferPtr+20, 4);
// // //     memcpy(&head->rblock, bufferPtr+12, 4);
// // //     memcpy(&head->lblock, bufferPtr+8, 4);

// // //     return SUCCESS;
// // // }

// // // int RecBuffer::getRecord(union Attribute *rec, int slotNum)
// // // {
// // //     unsigned char *bufferPtr;
// // //     int ret = loadBlockAndGetBufferPtr(&bufferPtr);
// // //     if (ret != SUCCESS) {
// // //         return ret;
// // //     }

// // //     struct HeadInfo head;
// // //     if (BlockBuffer::getHeader(&head) != SUCCESS) {
// // //         return E_INVALIDBLOCK;
// // //     }

// // //     int attrCount = head.numAttrs;
// // //     int slotCount = head.numSlots;
    
// // //     // unsigned char buffer[BLOCK_SIZE];
// // //     // Disk::readBlock(buffer, this->blockNum);

    
// // //     int recordSize = attrCount * ATTR_SIZE;

// // //     int offset = HEADER_SIZE + slotCount + (recordSize * slotNum);

// // //     unsigned char *slotPointer = bufferPtr + offset;

// // //     memcpy(rec, slotPointer, recordSize);

// // //     // printf("checking: %s\n", rec[RELCAT_REL_NAME_INDEX].sVal);

// // //     return SUCCESS;
// // // }

// // // int BlockBuffer::loadBlockAndGetBufferPtr(unsigned char **bufferPtr)
// // // {
// // //     int bufferNum = StaticBuffer::getBufferNum(this->blockNum);
    
// // //     if(bufferNum == E_BLOCKNOTINBUFFER)
// // //     {
// // //         bufferNum = StaticBuffer::getFreeBuffer(this->blockNum);

// // //         if (bufferNum == E_OUTOFBOUND) {
// // //         return E_OUTOFBOUND;
// // //         }

// // //         Disk::readBlock(StaticBuffer::blocks[bufferNum], this->blockNum);
// // //     }

// // //     *bufferPtr = StaticBuffer::blocks[bufferNum];

// // //     return SUCCESS;
// // // }


// // // Stage 4 - for select implementation

// // // int RecBuffer::getSlotMap(unsigned char *slotMap)
// // // {
// // //     unsigned char *bufferPtr;

// // //     int ret = loadBlockAndGetBufferPtr(&bufferPtr);
// // //     if (ret != SUCCESS)
// // //     {
// // //         return ret;
// // //     }

// // //     struct HeadInfo head;

// // //     getHeader(&head);

// // //     int slotCount = head.numSlots;

// // //     unsigned char *slotMapInBuffer = bufferPtr + HEADER_SIZE;

// // //     memcpy(slotMap, slotMapInBuffer, slotCount);

// // //     return SUCCESS;
// // // }

// // // int compareAttrs(Attribute a1, Attribute a2, int attrType)
// // // {
// // //     if(attrType == NUMBER)
// // //     {
// // //         return a1.nVal < a2.nVal ? 1 : (a1.nVal > a2.nVal ? -1 : 0) ;
// // //     }
// // //     return strcmp(a1.sVal, a2.sVal);
// // // }

// // // int BlockBuffer::getHeader(struct HeadInfo *head)
// // // {
// // //     unsigned char *bufferPtr;

// // //     int ret = loadBlockAndGetBufferPtr(&bufferPtr);
// // //     if(ret != SUCCESS) {
// // //         return ret;
// // //     }

// // //     // unsigned char buffer[BLOCK_SIZE];
// // //     // Disk::readBlock(bufferPtr, this->blockNum);

// // //     memcpy(&head->numSlots, bufferPtr+24, 4);
// // //     memcpy(&head->numEntries, bufferPtr+16, 4);
// // //     memcpy(&head->numAttrs, bufferPtr+20, 4);
// // //     memcpy(&head->rblock, bufferPtr+12, 4);
// // //     memcpy(&head->lblock, bufferPtr+8, 4);

// // //     return SUCCESS;
// // // }

// // // int RecBuffer::getRecord(union Attribute *rec, int slotNum)
// // // {
// // //     unsigned char *bufferPtr;
// // //     int ret = loadBlockAndGetBufferPtr(&bufferPtr);
// // //     if (ret != SUCCESS) {
// // //         return ret;
// // //     }

// // //     struct HeadInfo head;
// // //     if (BlockBuffer::getHeader(&head) != SUCCESS) {
// // //         return E_INVALIDBLOCK;
// // //     }

// // //     int attrCount = head.numAttrs;
// // //     int slotCount = head.numSlots;
    
// // //     // unsigned char buffer[BLOCK_SIZE];
// // //     // Disk::readBlock(buffer, this->blockNum);

    
// // //     int recordSize = attrCount * ATTR_SIZE;

// // //     int offset = HEADER_SIZE + slotCount + (recordSize * slotNum);

// // //     unsigned char *slotPointer = bufferPtr + offset;

// // //     memcpy(rec, slotPointer, recordSize);

// // //     // printf("checking: %s\n", rec[RELCAT_REL_NAME_INDEX].sVal);

// // //     return SUCCESS;
// // // }

// // // int RecBuffer::setRecord(union Attribute *rec, int slotNum)
// // // {
// // //     struct HeadInfo head;

// // //     if(BlockBuffer::getHeader(&head) != SUCCESS)
// // //     {
// // //         return E_INVALIDBLOCK;
// // //     }

// // //     int attrCount = head.numAttrs;
// // //     int slotCount = head.numSlots;

// // //     unsigned char buffer[BLOCK_SIZE];
// // //     // Disk::readBlock(buffer, this->blockNum);
// // //     //Stage - 6 using loadBlockAndGetBufferPtr 
// // //     // printf("yalla3\n");
// // //     int recordSize = attrCount * ATTR_SIZE;

// // //     int offset = HEADER_SIZE + slotCount + (recordSize * slotNum);

// // //     unsigned char *slotPointer = buffer + offset;

// // //     memcpy(slotPointer, rec, recordSize);

// // //     Disk::writeBlock(buffer, this->blockNum);

// // //     return SUCCESS;
// // // }

// // // int BlockBuffer::loadBlockAndGetBufferPtr(unsigned char **bufferPtr)
// // // {
// // //     int bufferNum = StaticBuffer::getBufferNum(this->blockNum);
    
// // //     if(bufferNum == E_BLOCKNOTINBUFFER)
// // //     {
// // //         bufferNum = StaticBuffer::getFreeBuffer(this->blockNum);

// // //         if (bufferNum == E_OUTOFBOUND) {
// // //             return E_OUTOFBOUND;
// // //         }

// // //         Disk::readBlock(StaticBuffer::blocks[bufferNum], this->blockNum);
// // //     }

// // //     *bufferPtr = StaticBuffer::blocks[bufferNum];

// // //     return SUCCESS;
// // // }

// // // // Stage 6 - writeback
// // // int RecBuffer::getSlotMap(unsigned char *slotMap)
// // // {
// // //     unsigned char *bufferPtr;

// // //     int ret = loadBlockAndGetBufferPtr(&bufferPtr);
// // //     if (ret != SUCCESS)
// // //     {
// // //         return ret;
// // //     }

// // //     struct HeadInfo head;

// // //     getHeader(&head);

// // //     int slotCount = head.numSlots;

// // //     unsigned char *slotMapInBuffer = bufferPtr + HEADER_SIZE;

// // //     memcpy(slotMap, slotMapInBuffer, slotCount);

// // //     return SUCCESS;
// // // }

// // // int compareAttrs(Attribute a1, Attribute a2, int attrType)
// // // {
// // //     if(attrType == NUMBER)
// // //     {
// // //         return a1.nVal < a2.nVal ? 1 : (a1.nVal > a2.nVal ? -1 : 0) ;
// // //     }
// // //     return strcmp(a1.sVal, a2.sVal);
// // // }

// // // int BlockBuffer::getHeader(struct HeadInfo *head)
// // // {
// // //     unsigned char *bufferPtr;

// // //     int ret = loadBlockAndGetBufferPtr(&bufferPtr);
// // //     if(ret != SUCCESS) {
// // //         return ret;
// // //     }

// // //     // unsigned char buffer[BLOCK_SIZE];
// // //     // Disk::readBlock(bufferPtr, this->blockNum);

// // //     memcpy(&head->numSlots, bufferPtr+24, 4);
// // //     memcpy(&head->numEntries, bufferPtr+16, 4);
// // //     memcpy(&head->numAttrs, bufferPtr+20, 4);
// // //     memcpy(&head->rblock, bufferPtr+12, 4);
// // //     memcpy(&head->lblock, bufferPtr+8, 4);

// // //     return SUCCESS;
// // // }

// // // int RecBuffer::getRecord(union Attribute *rec, int slotNum)
// // // {
// // //     unsigned char *bufferPtr;
// // //     int ret = loadBlockAndGetBufferPtr(&bufferPtr);
// // //     if (ret != SUCCESS) {
// // //         return ret;
// // //     }

// // //     struct HeadInfo head;
// // //     if (BlockBuffer::getHeader(&head) != SUCCESS) {
// // //         return E_INVALIDBLOCK;
// // //     }

// // //     int attrCount = head.numAttrs;
// // //     int slotCount = head.numSlots;
    
// // //     // unsigned char buffer[BLOCK_SIZE];
// // //     // Disk::readBlock(buffer, this->blockNum);

    
// // //     int recordSize = attrCount * ATTR_SIZE;

// // //     int offset = HEADER_SIZE + slotCount + (recordSize * slotNum);

// // //     unsigned char *slotPointer = bufferPtr + offset;

// // //     memcpy(rec, slotPointer, recordSize);

// // //     // printf("checking: %s\n", rec[RELCAT_REL_NAME_INDEX].sVal);

// // //     return SUCCESS;
// // // }

// // // int RecBuffer::setRecord(union Attribute *rec, int slotNum)
// // // {
// // //     struct HeadInfo head;

// // //     if(BlockBuffer::getHeader(&head) != SUCCESS)
// // //     {
// // //         return E_INVALIDBLOCK;
// // //     }

// // //     int attrCount = head.numAttrs;
// // //     int slotCount = head.numSlots;

// // //     if(slotNum < 0 || slotNum >= slotCount) {
// // //         // printf("slotNum out of bounds\n");
// // //         return E_OUTOFBOUND;
// // //     }

// // //     unsigned char *buffer;
// // //     // Disk::readBlock(buffer, this->blockNum);
// // //     //Stage - 6 using loadBlockAndGetBufferPtr 
// // //     int ret = loadBlockAndGetBufferPtr(&buffer);
// // //     if (ret != SUCCESS) {
// // //         return ret;
// // //     }
// // //     // printf("yalla3\n");
// // //     int recordSize = attrCount * ATTR_SIZE;

// // //     int offset = HEADER_SIZE + slotCount + (recordSize * slotNum);

// // //     unsigned char *slotPointer = buffer + offset;

// // //     memcpy(slotPointer, rec, recordSize);

// // //     ret = StaticBuffer::setDirtyBit(this->blockNum);
// // //     if (ret != SUCCESS) {
// // //         // printf("Error setting dirty bit: %d\n", ret);
// // //         // return ret;
// // //         return ret;
// // //     }

// // //     // Disk::writeBlock(buffer, this->blockNum);

// // //     return SUCCESS;
// // // }

// // // int BlockBuffer::loadBlockAndGetBufferPtr(unsigned char **bufferPtr)
// // // {
// // //     int bufferNum = StaticBuffer::getBufferNum(this->blockNum);
// // //     if(bufferNum == E_OUTOFBOUND)
// // //     {
// // //         return E_OUTOFBOUND;
// // //     }

// // //     if(bufferNum == E_BLOCKNOTINBUFFER)
// // //     {
// // //         bufferNum = StaticBuffer::getFreeBuffer(this->blockNum);

// // //         if (bufferNum < 0) {
// // //             return bufferNum;
// // //         }

// // //         Disk::readBlock(StaticBuffer::blocks[bufferNum], this->blockNum);
// // //     }
// // //     else if (bufferNum > 0)
// // //     {
// // //         for(int i = 0; i < BUFFER_CAPACITY; i++)
// // //         {
// // //             if(i != bufferNum)
// // //                 StaticBuffer::metainfo[i].timeStamp++;
// // //         }
// // //         StaticBuffer::metainfo[bufferNum].timeStamp = 0;
// // //     }


// // //     *bufferPtr = StaticBuffer::blocks[bufferNum];

// // //     return SUCCESS;
// // // }


// stage 10 now
#include "BlockBuffer.h"
#include <iostream> //for verification
#include <cstdlib>
#include <cstring>



BlockBuffer::BlockBuffer(int blockNum)
{
    this->blockNum = blockNum;
}

RecBuffer::RecBuffer(int blockNum) : BlockBuffer::BlockBuffer(blockNum) {}

// Stage 7 - insert

// constuctors for char blocktype
RecBuffer::RecBuffer() : BlockBuffer('R') {}

BlockBuffer::BlockBuffer(char blockType)
{
    int blocktypeint = -1;
    if(blockType == 'R')
    {
        blocktypeint = REC;
    }
    if(blockType == 'I')
    {
        blocktypeint = IND_INTERNAL;
    }
    if(blockType == 'L')
    {
        blocktypeint = IND_LEAF;
    }
    if(blocktypeint == -1) 
    {
        printf("Invalid Blocktype\n");
        return;
    }

    int blockNum = getFreeBlock(blocktypeint);
    if(blockNum < 0 || blockNum >= DISK_BLOCKS)
    {
        printf("Error: Block unavailable\n");
        this->blockNum = blockNum;
        return;
    }
    this->blockNum = blockNum;
}

int BlockBuffer::getBlockNum()
{
    return this->blockNum;
}

int BlockBuffer::setHeader(struct HeadInfo *head)
{
    unsigned char *bufferPtr;
    
    int ret = loadBlockAndGetBufferPtr(&bufferPtr);
    if (ret != SUCCESS) {
        return ret;
    }

    struct HeadInfo *bufferHeader = (struct HeadInfo *)(bufferPtr);

    // bufferHeader->blockType = head->blockType;
    bufferHeader->pblock = head->pblock;
    bufferHeader->lblock = head->lblock;
    bufferHeader->rblock = head->rblock;
    bufferHeader->numAttrs = head->numAttrs;
    bufferHeader->numEntries = head->numEntries;
    bufferHeader->numSlots = head->numSlots;
    
    ret = StaticBuffer::setDirtyBit(this->blockNum);
    if (ret != SUCCESS) {
        // printf("Error setting dirty bit: %d\n", ret);
        return ret;
    }
    return SUCCESS;
}

int BlockBuffer::setBlockType(int blockType)
{
    unsigned char *bufferPtr;
    
    int ret = loadBlockAndGetBufferPtr(&bufferPtr);
    if (ret != SUCCESS) {
        return ret;
    }
    // store the input block type in the first 4 bytes of the buffer.
    // (hint: cast bufferPtr to int32_t* and then assign it)
    int32_t *blockTypePtr = (int32_t*)bufferPtr;
    *blockTypePtr = blockType;

    StaticBuffer::blockAllocMap[this->blockNum] = blockType;

    ret = StaticBuffer::setDirtyBit(this->blockNum);
    if (ret != SUCCESS) {
        // printf("Error setting dirty bit: %d\n", ret);
        return ret;
    }

    return SUCCESS;
}

int BlockBuffer::getFreeBlock(int blockType)
{
    int blockNum = -1;
    for(int i = 0; i < DISK_BLOCKS; i++)
    {
        if(StaticBuffer::blockAllocMap[i] == UNUSED_BLK)
        {
            blockNum = i;
            break;
        }
    }
    if (blockNum == -1) {
        return E_DISKFULL; // No free block available
    }
    this->blockNum = blockNum;

    int bufferIndex = StaticBuffer::getFreeBuffer(blockNum);

    if (bufferIndex < 0 || bufferIndex >= BUFFER_CAPACITY) 
    {
        // printf("Error: Invalid buffer index %d\n", bufferIndex);
        return bufferIndex; // E_OUTOFBOUND or E_BLOCKNOTINBUFFER
    }

    struct HeadInfo head;
    // head.blockType = blockType; // to be done in setBlockType
    head.pblock = -1; // No parent block for new blocks
    head.lblock = -1; // No left sibling for new blocks
    head.rblock = -1; // No right sibling for new blocks
    head.numEntries = 0; // Initially no entries
    head.numAttrs = 0; // Initially no attributes
    head.numSlots = 0; // Initially no slots

    setHeader(&head);
    setBlockType(blockType);

    // printf("Allocated new block %d of type %d\n", blockNum, blockType);
    return blockNum; // Return the allocated block number
}

int RecBuffer::getSlotMap(unsigned char *slotMap)
{
    unsigned char *bufferPtr;

    int ret = loadBlockAndGetBufferPtr(&bufferPtr);
    if (ret != SUCCESS)
    {
        return ret;
    }

    RecBuffer recBlock(this->blockNum);

    struct HeadInfo head;
    recBlock.getHeader(&head);

    int slotCount = head.numSlots;

    unsigned char *slotMapInBuffer = bufferPtr + HEADER_SIZE;

    memcpy(slotMap, slotMapInBuffer, slotCount);

    return SUCCESS;
}

int RecBuffer::setSlotMap(unsigned char *slotMap)
{
    unsigned char *bufferPtr;
    int retVal;
    if((retVal = loadBlockAndGetBufferPtr(&bufferPtr)) != SUCCESS)
    {
        return retVal;
    }

    struct HeadInfo head;
    
    if((retVal = getHeader(&head)) != SUCCESS)
    {
        return retVal;
    }

    int numSlots = head.numSlots;

    unsigned char * slotMapPtr = bufferPtr + HEADER_SIZE;
    memcpy(slotMapPtr, slotMap, numSlots);
    
    retVal = StaticBuffer::setDirtyBit(this->blockNum);
    if (retVal != SUCCESS) {
        // printf("Error setting dirty bit: %d\n", retVal);
        return retVal;
    }

    return SUCCESS;
}

int compareAttrs(Attribute a1, Attribute a2, int attrType)
{
    if(attrType == NUMBER)
    {
        return (a1.nVal < a2.nVal) ? -1 : (a1.nVal > a2.nVal) ? 1 : 0 ;
    }
    int diff = strcmp(a1.sVal, a2.sVal) ;
    return  (diff < 0) ? -1 : (diff > 0) ? 1 : 0;
}

int BlockBuffer::getHeader(struct HeadInfo *head)
{
    unsigned char *bufferPtr;

    int ret = loadBlockAndGetBufferPtr(&bufferPtr);
    if(ret != SUCCESS) {
        return ret;
    }

    // unsigned char buffer[BLOCK_SIZE];
    // Disk::readBlock(bufferPtr, this->blockNum);

    memcpy(&head->numSlots, bufferPtr+24, 4);
    memcpy(&head->numEntries, bufferPtr+16, 4);
    memcpy(&head->numAttrs, bufferPtr+20, 4);
    memcpy(&head->rblock, bufferPtr+12, 4);
    memcpy(&head->lblock, bufferPtr+8, 4);
    memcpy(&head->pblock, bufferPtr+4, 4);
    memcpy(&head->blockType, bufferPtr, 4);

    return SUCCESS;
}

int RecBuffer::getRecord(union Attribute *rec, int slotNum)
{
    unsigned char *bufferPtr;
    int ret = loadBlockAndGetBufferPtr(&bufferPtr);
    if (ret != SUCCESS) {
        return ret;
    }

    struct HeadInfo head;
    if (BlockBuffer::getHeader(&head) != SUCCESS) {
        return E_INVALIDBLOCK;
    }

    int attrCount = head.numAttrs;
    int slotCount = head.numSlots;
    
    // unsigned char buffer[BLOCK_SIZE];
    // Disk::readBlock(buffer, this->blockNum);

    
    int recordSize = attrCount * ATTR_SIZE;

    int offset = HEADER_SIZE + slotCount + (recordSize * slotNum);

    unsigned char *slotPointer = bufferPtr + offset;

    memcpy(rec, slotPointer, recordSize);

    // printf("checking: %s\n", rec[RELCAT_REL_NAME_INDEX].sVal);

    return SUCCESS;
}

int RecBuffer::setRecord(union Attribute *rec, int slotNum)
{
    struct HeadInfo head;

    if(BlockBuffer::getHeader(&head) != SUCCESS)
    {
        return E_INVALIDBLOCK;
    }

    int attrCount = head.numAttrs;
    int slotCount = head.numSlots;

    if(slotNum < 0 || slotNum >= slotCount) {
        // printf("slotNum out of bounds\n");
        return E_OUTOFBOUND;
    }

    unsigned char *buffer;
    // Disk::readBlock(buffer, this->blockNum);
    //Stage - 6 using loadBlockAndGetBufferPtr 
    int ret = loadBlockAndGetBufferPtr(&buffer);
    if (ret != SUCCESS) {
        return ret;
    }
    // printf("yalla3\n");
    int recordSize = attrCount * ATTR_SIZE;

    int offset = HEADER_SIZE + slotCount + (recordSize * slotNum);

    unsigned char *slotPointer = buffer + offset;

    memcpy(slotPointer, rec, recordSize);

    ret = StaticBuffer::setDirtyBit(this->blockNum);
    if (ret != SUCCESS) {
        // printf("Error setting dirty bit: %d\n", ret);
        // return ret;
        return ret;
    }

    // Disk::writeBlock(buffer, this->blockNum);

    return SUCCESS;
}

int BlockBuffer::loadBlockAndGetBufferPtr(unsigned char **bufferPtr)
{
    int bufferNum = StaticBuffer::getBufferNum(this->blockNum);
    if(bufferNum == E_OUTOFBOUND)
    {
        return E_OUTOFBOUND;
    }

    if(bufferNum == E_BLOCKNOTINBUFFER)
    {
        bufferNum = StaticBuffer::getFreeBuffer(this->blockNum);

        if (bufferNum < 0) {
            return bufferNum;
        }

        Disk::readBlock(StaticBuffer::blocks[bufferNum], this->blockNum);
    }
    else if (bufferNum > 0)
    {
        for(int i = 0; i < BUFFER_CAPACITY; i++)
        {
            if(i != bufferNum)
                StaticBuffer::metainfo[i].timeStamp++;
        }
        StaticBuffer::metainfo[bufferNum].timeStamp = 0;
    }


    *bufferPtr = StaticBuffer::blocks[bufferNum];

    return SUCCESS;
}

// Stage 8 - create and delete Table
// function to release the block
void BlockBuffer::releaseBlock()
{
    if (this->blockNum < 0 || this->blockNum >= DISK_BLOCKS) {
        std::cout << "Invalid block number, freeing it" << this->blockNum << std::endl;
        StaticBuffer::blockAllocMap[this->blockNum] = UNUSED_BLK;
        return;
    }
    else
    {
        int bufferNum = StaticBuffer::getBufferNum(this->blockNum);
        if(bufferNum != E_BLOCKNOTINBUFFER)
        {
            if(bufferNum >= 0 && bufferNum < BUFFER_CAPACITY)
                StaticBuffer::metainfo[bufferNum].free = true;
            
            StaticBuffer::blockAllocMap[this->blockNum] = UNUSED_BLK;

            this->blockNum = INVALID_BLOCKNUM; // Reset block number to indicate release
        }
    }
}


//Stage 10 - Index Block Buffer
IndBuffer::IndBuffer(int blockNum) : BlockBuffer::BlockBuffer(blockNum) {}
IndBuffer::IndBuffer(char blockType) : BlockBuffer::BlockBuffer(blockType) {}

IndInternal::IndInternal() : IndBuffer('I'){}
IndInternal::IndInternal(int blockNum) : IndBuffer(blockNum) {}

IndLeaf::IndLeaf() : IndBuffer('L'){}
IndLeaf::IndLeaf(int blockNum) : IndBuffer(blockNum) {}


int IndInternal::getEntry(void *ptr, int indexNum)
{
    if (indexNum < 0 || indexNum >= MAX_KEYS_INTERNAL) return E_OUTOFBOUND;

    unsigned char *bufferPtr;
    int ret = loadBlockAndGetBufferPtr(&bufferPtr);
    if(ret != SUCCESS)
    {
        return ret;
    }

    struct InternalEntry *internalEntry = (struct InternalEntry *)ptr;

    unsigned char *entryPtr = bufferPtr + HEADER_SIZE + (indexNum * 20);

    memcpy(&(internalEntry->lChild), entryPtr, sizeof(int32_t));
    memcpy(&(internalEntry->attrVal), entryPtr + 4, sizeof(Attribute));
    memcpy(&(internalEntry->rChild), entryPtr + 20, 4);

    return SUCCESS;
}

int IndLeaf::getEntry(void *ptr, int indexNum)
{
    if (indexNum < 0 || indexNum >= MAX_KEYS_INTERNAL) return E_OUTOFBOUND;

    unsigned char *bufferPtr;
    int ret = loadBlockAndGetBufferPtr(&bufferPtr);
    if(ret != SUCCESS)
    {
        return ret;
    }

    // struct InternalEntry *internalEntry = (struct InternalEntry *)ptr;

    unsigned char *entryPtr = bufferPtr + HEADER_SIZE + (indexNum * LEAF_ENTRY_SIZE);

    memcpy((struct Index *)ptr, entryPtr, LEAF_ENTRY_SIZE);

    return SUCCESS;
}

// Stage-11
int IndInternal::setEntry(void *ptr, int indexNum)
{
	if(indexNum < 0 || indexNum >= MAX_KEYS_INTERNAL) return E_OUTOFBOUND;

    unsigned char * buffer;

    int ret = loadBlockAndGetBufferPtr(&buffer);
    if (ret != SUCCESS) return ret;

    struct InternalEntry *internalEntry = (struct InternalEntry *)ptr;

    unsigned char *entryPtr = buffer + HEADER_SIZE + (indexNum*20);

    memcpy(entryPtr, &(internalEntry->lChild), sizeof(int32_t));
    memcpy(entryPtr + 4, &(internalEntry->attrVal), sizeof(Attribute));
    memcpy(entryPtr + 20, &(internalEntry->rChild), 4);

    return SUCCESS;
}

int IndLeaf::setEntry(void *ptr, int indexNum)
{
    if (indexNum < 0 || indexNum >= MAX_KEYS_LEAF) return E_OUTOFBOUND;

    unsigned char *bufferPtr;
	int ret = loadBlockAndGetBufferPtr(&bufferPtr);

	if (ret != SUCCESS) return ret;
    
	unsigned char *entryPtr = bufferPtr + HEADER_SIZE + (indexNum * LEAF_ENTRY_SIZE);
    memcpy(entryPtr, (struct Index *)ptr, LEAF_ENTRY_SIZE);

    return SUCCESS;
}