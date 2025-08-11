#include "BlockAccess.h"
#include <stdio.h>
#include <cstring>

//Stage 4 select

RecId BlockAccess::linearSearch(int relId, char *attrName, Attribute attrVal, int op)
{
    // printf("asdjhf\n");
    RecId prevRecId;
    RelCacheTable::getSearchIndex(relId, &prevRecId);
    // printf("linearseacrch 1\n");
    int block = prevRecId.block;
    int slot = prevRecId.slot+1;
    // printf("here\n");
    if(prevRecId.block == -1 && prevRecId.slot == -1)
    {
        RelCatEntry * relcatEntry = new RelCatEntry;
        // printf("last\n");
        RelCacheTable::getRelCatEntry(relId, relcatEntry);
        // printf("here2\n");
        block = relcatEntry->firstBlk;
        slot = 0;
        // printf("here3\n");
    }
    // printf("linearseacrch 2\n");
    // else
    // {
        
    // }
    RelCatEntry relcatEntry;
    // printf("last\n");
    RelCacheTable::getRelCatEntry(relId, &relcatEntry);
    while(block != -1)
    {
        RecBuffer currBlock(block);
        
        struct HeadInfo head;
        currBlock.getHeader(&head);
        // printf("linearseacrch 3\n");
        union Attribute rec[head.numAttrs];
        // printf("linearseacrch 4\n");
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

        currBlock.getRecord(rec, slot);
        // int attrOffset;
        // AttrCatEntry * attrCatEntry;
        // for(int j = 0; j < head.numAttrs; j++)
        // {
        //     // AttrCatEntry * attrCatEntry;
        //     AttrCacheTable::getAttrCatEntry(relId, j, attrCatEntry);

        //     if(strcmp(attrName, attrCatEntry->attrName) == 0)
        //     {
        //         attrOffset = j;
        //         break;
        //     }
        // }

        AttrCatEntry * attrCatEntry = new AttrCatEntry;
        AttrCacheTable::getAttrCatEntry(relId, attrName, attrCatEntry);
        // printf("BlockAccess::linearSearch: attrName: %s, attrVal: %s\n", attrName, attrVal.sVal);
        int attrOffset = attrCatEntry->offset;

        // printf("BlockAccess::linearSearch: attrOffset: %d\n", attrOffset);
        Attribute currAttr = rec[attrOffset];

        // printf("BlockAccess::linearSearch: currAttr: %s\n", currAttr.sVal);

        int cmpVal = compareAttrs(attrVal, currAttr, attrCatEntry->attrType);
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
