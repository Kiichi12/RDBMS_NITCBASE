#include "BlockBuffer.h"
// #include <iostream> //for verification
#include <cstdlib>
#include <cstring>



BlockBuffer::BlockBuffer(int blockNum)
{
    this->blockNum = blockNum;
}

RecBuffer::RecBuffer(int blockNum) : BlockBuffer::BlockBuffer(blockNum) {}

// // Stage 2 - Buffer Layer

// int BlockBuffer::getHeader(struct HeadInfo *head)
// {
//     unsigned char buffer[BLOCK_SIZE];
//     Disk::readBlock(buffer, this->blockNum);
//     memcpy(&head->numSlots, buffer+24,4);
//     memcpy(&head->numEntries, buffer+16,4);
//     memcpy(&head->numAttrs, buffer+20,4);
//     memcpy(&head->rblock, buffer+12,4);
//     memcpy(&head->lblock, buffer+8,4);

//     return SUCCESS;
// }

// int RecBuffer::getRecord(union Attribute *rec, int slotNum)
// {
//     struct HeadInfo head;
//     // printf("yalla1\n");
//     if (BlockBuffer::getHeader(&head) != SUCCESS) {
//     // getHeader(&head);
//         return E_INVALIDBLOCK;
//     }
//     // printf("yalla2\n");
//     int attrCount = head.numAttrs;
//     int slotCount = head.numSlots;
    
//     unsigned char buffer[BLOCK_SIZE];
//     Disk::readBlock(buffer, this->blockNum);
//     // printf("yalla3\n");
//     int recordSize = attrCount * ATTR_SIZE;

//     int offset = HEADER_SIZE + slotCount + (recordSize * slotNum);

//     unsigned char *slotPointer = buffer + offset;

//     memcpy(rec, slotPointer, recordSize);

//     return SUCCESS;
// }

// // Stage 2 exercise 2
// int RecBuffer::setRecord(union Attribute *rec, int slotNum)
// {
//     struct HeadInfo head;

//     if(BlockBuffer::getHeader(&head) != SUCCESS)
//     {
//         return E_INVALIDBLOCK;
//     }

//     int attrCount = head.numAttrs;
//     int slotCount = head.numSlots;

//     unsigned char buffer[BLOCK_SIZE];
//     Disk::readBlock(buffer, this->blockNum);
//     // printf("yalla3\n");
//     int recordSize = attrCount * ATTR_SIZE;

//     int offset = HEADER_SIZE + slotCount + (recordSize * slotNum);

//     unsigned char *slotPointer = buffer + offset;

//     memcpy(slotPointer, rec, recordSize);

//     Disk::writeBlock(buffer, this->blockNum);

//     return SUCCESS;
// }


// // Stage 3 - BufferLayer

// int BlockBuffer::getHeader(struct HeadInfo *head)
// {
//     unsigned char *bufferPtr;

//     int ret = loadBlockAndGetBufferPtr(&bufferPtr);
//     if(ret != SUCCESS) {
//         return ret;
//     }

//     // unsigned char buffer[BLOCK_SIZE];
//     // Disk::readBlock(bufferPtr, this->blockNum);

//     memcpy(&head->numSlots, bufferPtr+24, 4);
//     memcpy(&head->numEntries, bufferPtr+16, 4);
//     memcpy(&head->numAttrs, bufferPtr+20, 4);
//     memcpy(&head->rblock, bufferPtr+12, 4);
//     memcpy(&head->lblock, bufferPtr+8, 4);

//     return SUCCESS;
// }

// int RecBuffer::getRecord(union Attribute *rec, int slotNum)
// {
//     unsigned char *bufferPtr;
//     int ret = loadBlockAndGetBufferPtr(&bufferPtr);
//     if (ret != SUCCESS) {
//         return ret;
//     }

//     struct HeadInfo head;
//     if (BlockBuffer::getHeader(&head) != SUCCESS) {
//         return E_INVALIDBLOCK;
//     }

//     int attrCount = head.numAttrs;
//     int slotCount = head.numSlots;
    
//     // unsigned char buffer[BLOCK_SIZE];
//     // Disk::readBlock(buffer, this->blockNum);

    
//     int recordSize = attrCount * ATTR_SIZE;

//     int offset = HEADER_SIZE + slotCount + (recordSize * slotNum);

//     unsigned char *slotPointer = bufferPtr + offset;

//     memcpy(rec, slotPointer, recordSize);

//     // printf("checking: %s\n", rec[RELCAT_REL_NAME_INDEX].sVal);

//     return SUCCESS;
// }

// int BlockBuffer::loadBlockAndGetBufferPtr(unsigned char **bufferPtr)
// {
//     int bufferNum = StaticBuffer::getBufferNum(this->blockNum);
    
//     if(bufferNum == E_BLOCKNOTINBUFFER)
//     {
//         bufferNum = StaticBuffer::getFreeBuffer(this->blockNum);

//         if (bufferNum == E_OUTOFBOUND) {
//         return E_OUTOFBOUND;
//         }

//         Disk::readBlock(StaticBuffer::blocks[bufferNum], this->blockNum);
//     }

//     *bufferPtr = StaticBuffer::blocks[bufferNum];

//     return SUCCESS;
// }


// Stage 4 - for select implementation

// int RecBuffer::getSlotMap(unsigned char *slotMap)
// {
//     unsigned char *bufferPtr;

//     int ret = loadBlockAndGetBufferPtr(&bufferPtr);
//     if (ret != SUCCESS)
//     {
//         return ret;
//     }

//     struct HeadInfo head;

//     getHeader(&head);

//     int slotCount = head.numSlots;

//     unsigned char *slotMapInBuffer = bufferPtr + HEADER_SIZE;

//     memcpy(slotMap, slotMapInBuffer, slotCount);

//     return SUCCESS;
// }

// int compareAttrs(Attribute a1, Attribute a2, int attrType)
// {
//     if(attrType == NUMBER)
//     {
//         return a1.nVal < a2.nVal ? 1 : (a1.nVal > a2.nVal ? -1 : 0) ;
//     }
//     return strcmp(a1.sVal, a2.sVal);
// }

// int BlockBuffer::getHeader(struct HeadInfo *head)
// {
//     unsigned char *bufferPtr;

//     int ret = loadBlockAndGetBufferPtr(&bufferPtr);
//     if(ret != SUCCESS) {
//         return ret;
//     }

//     // unsigned char buffer[BLOCK_SIZE];
//     // Disk::readBlock(bufferPtr, this->blockNum);

//     memcpy(&head->numSlots, bufferPtr+24, 4);
//     memcpy(&head->numEntries, bufferPtr+16, 4);
//     memcpy(&head->numAttrs, bufferPtr+20, 4);
//     memcpy(&head->rblock, bufferPtr+12, 4);
//     memcpy(&head->lblock, bufferPtr+8, 4);

//     return SUCCESS;
// }

// int RecBuffer::getRecord(union Attribute *rec, int slotNum)
// {
//     unsigned char *bufferPtr;
//     int ret = loadBlockAndGetBufferPtr(&bufferPtr);
//     if (ret != SUCCESS) {
//         return ret;
//     }

//     struct HeadInfo head;
//     if (BlockBuffer::getHeader(&head) != SUCCESS) {
//         return E_INVALIDBLOCK;
//     }

//     int attrCount = head.numAttrs;
//     int slotCount = head.numSlots;
    
//     // unsigned char buffer[BLOCK_SIZE];
//     // Disk::readBlock(buffer, this->blockNum);

    
//     int recordSize = attrCount * ATTR_SIZE;

//     int offset = HEADER_SIZE + slotCount + (recordSize * slotNum);

//     unsigned char *slotPointer = bufferPtr + offset;

//     memcpy(rec, slotPointer, recordSize);

//     // printf("checking: %s\n", rec[RELCAT_REL_NAME_INDEX].sVal);

//     return SUCCESS;
// }

// int RecBuffer::setRecord(union Attribute *rec, int slotNum)
// {
//     struct HeadInfo head;

//     if(BlockBuffer::getHeader(&head) != SUCCESS)
//     {
//         return E_INVALIDBLOCK;
//     }

//     int attrCount = head.numAttrs;
//     int slotCount = head.numSlots;

//     unsigned char buffer[BLOCK_SIZE];
//     // Disk::readBlock(buffer, this->blockNum);
//     //Stage - 6 using loadBlockAndGetBufferPtr 
//     // printf("yalla3\n");
//     int recordSize = attrCount * ATTR_SIZE;

//     int offset = HEADER_SIZE + slotCount + (recordSize * slotNum);

//     unsigned char *slotPointer = buffer + offset;

//     memcpy(slotPointer, rec, recordSize);

//     Disk::writeBlock(buffer, this->blockNum);

//     return SUCCESS;
// }

// int BlockBuffer::loadBlockAndGetBufferPtr(unsigned char **bufferPtr)
// {
//     int bufferNum = StaticBuffer::getBufferNum(this->blockNum);
    
//     if(bufferNum == E_BLOCKNOTINBUFFER)
//     {
//         bufferNum = StaticBuffer::getFreeBuffer(this->blockNum);

//         if (bufferNum == E_OUTOFBOUND) {
//             return E_OUTOFBOUND;
//         }

//         Disk::readBlock(StaticBuffer::blocks[bufferNum], this->blockNum);
//     }

//     *bufferPtr = StaticBuffer::blocks[bufferNum];

//     return SUCCESS;
// }

// Stage 6 - writeback
int RecBuffer::getSlotMap(unsigned char *slotMap)
{
    unsigned char *bufferPtr;

    int ret = loadBlockAndGetBufferPtr(&bufferPtr);
    if (ret != SUCCESS)
    {
        return ret;
    }

    struct HeadInfo head;

    getHeader(&head);

    int slotCount = head.numSlots;

    unsigned char *slotMapInBuffer = bufferPtr + HEADER_SIZE;

    memcpy(slotMap, slotMapInBuffer, slotCount);

    return SUCCESS;
}

int compareAttrs(Attribute a1, Attribute a2, int attrType)
{
    if(attrType == NUMBER)
    {
        return a1.nVal < a2.nVal ? 1 : (a1.nVal > a2.nVal ? -1 : 0) ;
    }
    return strcmp(a1.sVal, a2.sVal);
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
 