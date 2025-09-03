#include "StaticBuffer.h"

// #include <iostream> // for verification

// // Stage3

// unsigned char StaticBuffer::blocks[BUFFER_CAPACITY][BLOCK_SIZE];
// struct BufferMetaInfo StaticBuffer::metainfo[BUFFER_CAPACITY];

// StaticBuffer::StaticBuffer()
// {
//     // initilaise all blocks as free
//     // printf("initilaise all blocks as free\n");
//     for(int i = 0; i < BUFFER_CAPACITY; i++)
//     {
//         metainfo[i].free = true;
//     }
//     // printf("Done initialsing");
// }

// StaticBuffer::~StaticBuffer() {
//     // printf("Destructor called!\n");
// }

// int StaticBuffer::getFreeBuffer(int blockNum)
// {
//     if(blockNum < 0 || blockNum > DISK_BLOCKS){
//         // printf("blockNum out of bounds\n");
//         return E_OUTOFBOUND;
//     }

//     int allocatedBuffer = -1;

//     for(int i = 0; i < BUFFER_CAPACITY; i++)
//     {
//         if(metainfo[i].free)
//         {
//             // printf("found free block in buffer metainfo : %d\n", i);
//             allocatedBuffer = i;
//             break;
//         }
//     }

//     if(allocatedBuffer == -1)
//     {
//         // return 
//         // printf("Buffer is full\n");
//     }

//     metainfo[allocatedBuffer].free = false;
//     metainfo[allocatedBuffer].blockNum = blockNum;

//     // printf("buffer block: %d now points to - %d\n", allocatedBuffer, blockNum);

//     return allocatedBuffer;
// }

// int StaticBuffer::getBufferNum(int blockNum)
// {
//     if(blockNum < 0 || blockNum > DISK_BLOCKS)
//     {
//         // printf("blockNum: %d out of bound\n", blockNum);
//         return E_OUTOFBOUND;
//     }

//     for(int i = 0; i < BUFFER_CAPACITY; i++)
//     {
//         if(metainfo[i].blockNum == blockNum)
//         {
//             // printf("block %d found in buffer : %d\n", blockNum, i);
//             return i;
//         }
//     }

//     return E_BLOCKNOTINBUFFER;
// }


// // Stage 6 - writeback

// unsigned char StaticBuffer::blocks[BUFFER_CAPACITY][BLOCK_SIZE];
// struct BufferMetaInfo StaticBuffer::metainfo[BUFFER_CAPACITY];

// StaticBuffer::StaticBuffer()
// {
//     // initilaise all blocks as free
//     // printf("initilaise all blocks as free\n");
//     for(int i = 0; i < BUFFER_CAPACITY; i++)
//     {
//         metainfo[i].free = true;
//         metainfo[i].blockNum = -1;
//         metainfo[i].dirty = false;
//         metainfo[i].timeStamp = -1;
//     }
//     // printf("Done initialsing");
// }
// // writing back to disk
// StaticBuffer::~StaticBuffer() {
//     // printf("Destructor called!\n");
//     for(int i = 0; i < BUFFER_CAPACITY; i++)
//     {
//         if(!metainfo[i].free && metainfo[i].dirty)
//         {
//             // printf("Writing back block %d to disk\n", metainfo[i].blockNum);
//             Disk::writeBlock(blocks[i], metainfo[i].blockNum);
//             // printf("Done writing back block %d to disk\n", metainfo[i].blockNum);
//         }
//     }
    
// }

// // Stage 6 - to get a free buffer or replace the lru buffer
// int StaticBuffer::getFreeBuffer(int blockNum)
// {
//     if(blockNum < 0 || blockNum > DISK_BLOCKS){
//         // printf("blockNum out of bounds\n");
//         return E_OUTOFBOUND;
//     }
//     for(int i = 0; i < BUFFER_CAPACITY; i++)
//     {
//         metainfo[i].timeStamp++;
//     }
//     int allocatedBuffer = -1;

//     for(int i = 0; i < BUFFER_CAPACITY; i++)
//     {
//         if(metainfo[i].free)
//         {
//             // printf("found free block in buffer metainfo : %d\n", i);
//             allocatedBuffer = i;
//             break;
//         }
//     }

//     if(allocatedBuffer == -1)
//     {
//         // find the least recently used buffer
//         int lastTimestamp = -1, bufferNum = -1;
// 		for (int i = 0; i < BUFFER_CAPACITY; i++) 
//         {
// 			if (metainfo[i].timeStamp > lastTimestamp) 
//             {
// 				lastTimestamp = metainfo[i].timeStamp;
// 				bufferNum = i;
// 			}
//         }
//         if(metainfo[bufferNum].dirty)
//             Disk::writeBlock(blocks[bufferNum], metainfo[bufferNum].blockNum);
//         allocatedBuffer = bufferNum;
//         // printf("Buffer is full, replacing block %d with block %d\n", metainfo[allocatedBuffer].blockNum, blockNum);
//     }

//     metainfo[allocatedBuffer].free = false;
//     metainfo[allocatedBuffer].blockNum = blockNum;
//     metainfo[allocatedBuffer].dirty = false;
//     metainfo[allocatedBuffer].timeStamp = 0;

//     // printf("buffer block: %d now points to - %d\n", allocatedBuffer, blockNum);

//     return allocatedBuffer;
// }

// int StaticBuffer::setDirtyBit(int blockNum)
// {
//     int bufferNum = getBufferNum(blockNum);
//     if(bufferNum == E_BLOCKNOTINBUFFER || bufferNum == E_OUTOFBOUND)
//     {
//         // printf("Block %d not found in buffer\n", blockNum);
//         return bufferNum; // E_BLOCKNOTINBUFFER
//     }

//     metainfo[bufferNum].dirty = true;
//     // printf("Set dirty bit for block %d in buffer %d\n", blockNum, bufferNum);
//     return SUCCESS;
// }

// int StaticBuffer::getBufferNum(int blockNum)
// {
//     if(blockNum < 0 || blockNum >= DISK_BLOCKS)
//     {
//         // printf("blockNum: %d out of bound\n", blockNum);
//         return E_OUTOFBOUND;
//     }

//     for(int i = 0; i < BUFFER_CAPACITY; i++)
//     {
//         if(metainfo[i].blockNum == blockNum)
//         {
//             // printf("block %d found in buffer : %d\n", blockNum, i);
//             return i;
//         }
//     }

//     return E_BLOCKNOTINBUFFER;
// }

// Stage 7 - Insert

unsigned char StaticBuffer::blocks[BUFFER_CAPACITY][BLOCK_SIZE];
struct BufferMetaInfo StaticBuffer::metainfo[BUFFER_CAPACITY];
unsigned char StaticBuffer::blockAllocMap[DISK_BLOCKS];

StaticBuffer::StaticBuffer()
{
    // copy the first 4 blocks from disk to buffer(blockAllocMap)
    for(int i = 0, k = 0; i < 4; i++)
    {
        unsigned char block[BLOCK_SIZE];
        Disk::readBlock(block, i);
        

        for(int j = 0; j < BLOCK_SIZE; j++, k++)
        {
            StaticBuffer::blockAllocMap[k] = block[j];
        }
    }

    // initilaise all blocks as free
    // printf("initilaise all blocks as free\n");
    for(int i = 0; i < BUFFER_CAPACITY; i++)
    {
        metainfo[i].free = true;
        metainfo[i].blockNum = -1;
        metainfo[i].dirty = false;
        metainfo[i].timeStamp = -1;
    }
    // printf("Done initialsing");
}


// writing back to disk
StaticBuffer::~StaticBuffer() {
    // printf("Destructor called!\n");
    for(int i = 0, k = 0; i < 4; i++)
    {
        unsigned char block[BLOCK_SIZE];
        for(int j = 0; j < BLOCK_SIZE; j++, k++)
        {
            block[j] = StaticBuffer::blockAllocMap[k];
        }
        Disk::writeBlock(block, i);
    }

    for(int i = 0; i < BUFFER_CAPACITY; i++)
    {
        if(!metainfo[i].free && metainfo[i].dirty)
        {
            // printf("Writing back block %d to disk\n", metainfo[i].blockNum);
            Disk::writeBlock(blocks[i], metainfo[i].blockNum);
            // printf("Done writing back block %d to disk\n", metainfo[i].blockNum);
        }
    }
    
}

// Stage 6 - to get a free buffer or replace the lru buffer
int StaticBuffer::getFreeBuffer(int blockNum)
{
    if(blockNum < 0 || blockNum > DISK_BLOCKS){
        // printf("blockNum out of bounds\n");
        return E_OUTOFBOUND;
    }
    for(int i = 0; i < BUFFER_CAPACITY; i++)
    {
        metainfo[i].timeStamp++;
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
        // find the least recently used buffer
        int lastTimestamp = -1, bufferNum = -1;
		for (int i = 0; i < BUFFER_CAPACITY; i++) 
        {
			if (metainfo[i].timeStamp > lastTimestamp) 
            {
				lastTimestamp = metainfo[i].timeStamp;
				bufferNum = i;
			}
        }
        if(metainfo[bufferNum].dirty)
            Disk::writeBlock(blocks[bufferNum], metainfo[bufferNum].blockNum);
        allocatedBuffer = bufferNum;
        // printf("Buffer is full, replacing block %d with block %d\n", metainfo[allocatedBuffer].blockNum, blockNum);
    }

    metainfo[allocatedBuffer].free = false;
    metainfo[allocatedBuffer].blockNum = blockNum;
    metainfo[allocatedBuffer].dirty = false;
    metainfo[allocatedBuffer].timeStamp = 0;

    // printf("buffer block: %d now points to - %d\n", allocatedBuffer, blockNum);

    return allocatedBuffer;
}

int StaticBuffer::setDirtyBit(int blockNum)
{
    int bufferNum = getBufferNum(blockNum);
    if(bufferNum == E_BLOCKNOTINBUFFER || bufferNum == E_OUTOFBOUND)
    {
        // printf("Block %d not found in buffer\n", blockNum);
        return bufferNum; // E_BLOCKNOTINBUFFER
    }

    metainfo[bufferNum].dirty = true;
    // printf("Set dirty bit for block %d in buffer %d\n", blockNum, bufferNum);
    return SUCCESS;
}

int StaticBuffer::getBufferNum(int blockNum)
{
    if(blockNum < 0 || blockNum >= DISK_BLOCKS)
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

int StaticBuffer::getStaticBlockType(int blockNum)
{
    if(blockNum < 0 || blockNum >= DISK_BLOCKS) 
    {
        return E_OUTOFBOUND;
    }

    return (int)blockAllocMap[blockNum];
}