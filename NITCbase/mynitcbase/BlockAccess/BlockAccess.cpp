#include "BlockAccess.h"
#include <stdio.h>
#include <cstring>

//Stage 4 select

RecId BlockAccess::linearSearch(int relId, char *attrName, Attribute attrVal, int op)
{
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
    
    while(block != -1)
    {
        RecBuffer currBlock(block);
        
        struct HeadInfo head;
        currBlock.getHeader(&head);
        // printf("linearseacrch 3\n");
        union Attribute rec[head.numAttrs];
        currBlock.getRecord(rec, slot);
        // printf("linearseacrch 4\n");
        unsigned char slotMap[head.numSlots];
        currBlock.getSlotMap(slotMap);
        // printf("linearseacrch 5\n");
        if(slot >= head.numSlots)
        {
            block = head.rblock;
            slot = 0;
            continue;
        }
        
        if(slotMap[slot] == SLOT_UNOCCUPIED)
        {
            slot++;
            continue;
        }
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

        int attrOffset = attrCatEntry->offset;

        Attribute currAttr = rec[attrOffset];

        int cmpVal = compareAttrs(attrVal, currAttr, attrCatEntry->attrType);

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

            return RecId{block, slot};
        }
        slot++;
    }
    return RecId{-1, -1};
}
