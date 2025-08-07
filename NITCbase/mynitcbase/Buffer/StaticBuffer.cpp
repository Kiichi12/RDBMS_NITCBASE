#include "StaticBuffer.h"

// #include <iostream> // for verification

// Stage3

unsigned char StaticBuffer::blocks[BUFFER_CAPACITY][BLOCK_SIZE];
struct BufferMetaInfo StaticBuffer::metainfo[BUFFER_CAPACITY];

StaticBuffer::StaticBuffer()
{
    // initilaise all blocks as free
    // printf("initilaise all blocks as free\n");
    for(int i = 0; i < BUFFER_CAPACITY; i++)
    {
        metainfo[i].free = true;
    }
    // printf("Done initialsing");
}

StaticBuffer::~StaticBuffer() {
    // printf("Destructor called!\n");
}

int StaticBuffer::getFreeBuffer(int blockNum)
{
    if(blockNum < 0 || blockNum > DISK_BLOCKS){
        // printf("blockNum out of bounds\n");
        return E_OUTOFBOUND;
    }

    int allocatedBuffer = -1;

    for(int i = 0; i < BUFFER_CAPACITY; i++)
    {
        if(metainfo[i].free)
        {
            // printf("found free block in buffer metainfo : %d\n", i);
            allocatedBuffer = i;
            break;
        }
    }

    if(allocatedBuffer == -1)
    {
        // return 
        // printf("Buffer is full\n");
    }

    metainfo[allocatedBuffer].free = false;
    metainfo[allocatedBuffer].blockNum = blockNum;

    // printf("buffer block: %d now points to - %d\n", allocatedBuffer, blockNum);

    return allocatedBuffer;
}

int StaticBuffer::getBufferNum(int blockNum)
{
    if(blockNum < 0 || blockNum > DISK_BLOCKS)
    {
        // printf("blockNum: %d out of bound\n", blockNum);
        return E_OUTOFBOUND;
    }

    for(int i = 0; i < BUFFER_CAPACITY; i++)
    {
        if(metainfo[i].blockNum == blockNum)
        {
            // printf("block %d found in buffer : %d\n", blockNum, i);
            return i;
        }
    }

    return E_BLOCKNOTINBUFFER;
}