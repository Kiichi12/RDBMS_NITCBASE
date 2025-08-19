#include "Algebra.h"
#include <stdlib.h>
#include <stdio.h>
#include <cstring>
#include <string>

//Stage 4 - Select implementation
bool isNumber(char *str) 
{
  int len;
  float ignore;
  /*
    sscanf returns the number of elements read, so if there is no float matching
    the first %f, ret will be 0, else it'll be 1

    %n gets the number of characters read. this scanf sequence will read the
    first float ignoring all the whitespace before and after. and the number of
    characters read that far will be stored in len. if len == strlen(str), then
    the string only contains a float with/without whitespace. else, there's other
    characters.
  */
    
  int ret = sscanf(str, "%f %n", &ignore, &len);
  return ret == 1 && len == strlen(str);
}
int Algebra::select(char srcRel[ATTR_SIZE], char targetRel[ATTR_SIZE], char attr[ATTR_SIZE], int op, char strVal[ATTR_SIZE])
{
    int srcRelId = OpenRelTable::getRelId(srcRel);
    if(srcRelId == E_RELNOTOPEN)
    {
        return E_RELNOTOPEN;
    }

    AttrCatEntry attrCatEntry;
    if(AttrCacheTable::getAttrCatEntry(srcRelId, attr, &attrCatEntry) != SUCCESS)
    {
        // printf("Algebra::select: Attribute %s not found in relation %s\n", attr, srcRel);
        return E_ATTRNOTEXIST;
    }

    int attrType = attrCatEntry.attrType;
    Attribute attrVal;
    if(attrType == NUMBER)
    {
        if(isNumber(strVal))
        {
            attrVal.nVal = atof(strVal);
        }
        else
        {
            return E_ATTRTYPEMISMATCH;
        }
    }
    else if(attrType == STRING)
    {
        strcpy(attrVal.sVal, strVal);
    }

    RelCacheTable::resetSearchIndex(srcRelId);

    RelCatEntry relCatEntry;
    if(RelCacheTable::getRelCatEntry(srcRelId, &relCatEntry) != SUCCESS)
    {
        return E_RELNOTEXIST;
    }

    printf("|");
    for(int i = 0; i < relCatEntry.numAttrs; i++)
    {
        AttrCatEntry attrCatEntry;
        if(AttrCacheTable::getAttrCatEntry(srcRelId, i, &attrCatEntry) != SUCCESS)
        {
            return E_ATTRNOTEXIST;
        }
        printf(" %s |", attrCatEntry.attrName);
    }

    // // Stage 4 modification - print number of blocks used
    
    // if(strcmp(relCatEntry.relName, "RELATIONCAT") == 0)
    // {
    //     printf(" #Blocks |");
    // }

    printf("\n");

    while(true)
    {
        // printf("check1\n");
        RecId searchRes = BlockAccess::linearSearch(srcRelId, attr, attrVal, op);
        // printf("check2\n");
        if(searchRes.block != -1 && searchRes.slot != -1)
        {
            // printf("check3\n");
            union Attribute record[relCatEntry.numAttrs];
            RecBuffer currBlock(searchRes.block);
            currBlock.getRecord(record, searchRes.slot);
            // printf("check4\n");
            printf("|");
            for(int i = 0; i < relCatEntry.numAttrs; i++)
            {
                //check if the record is tring or num

                // print the values from the record
                // printf("check5\n");

                bool isString = true;
                // Check if the first character is printable ASCII (32-126)
                if (record[i].sVal[0] < 32 || record[i].sVal[0] > 126) {
                    isString = false;
                }
                
                // Check if the string is null-terminated within ATTR_SIZE
                bool hasNullTerminator = false;
                for (int j = 0; j < ATTR_SIZE; j++) {
                    if (record[i].sVal[j] == '\0') {
                        hasNullTerminator = true;
                        break;
                    }
                }
                // printf("check6\n");
                isString = isString && hasNullTerminator;

                if(isString)
                {
                    printf(" %s |", record[i].sVal);
                }
                else
                {
                    printf(" %g |", record[i].nVal);
                }
            }

            // // Stage 4 modification - print number of blocks used 
            // if(strcmp(relCatEntry.relName, "RELATIONCAT") == 0)
            // {
            //     int relId2 = OpenRelTable::getRelId(record[0].sVal);
            //     RelCatEntry relCatEntry2;
            //     RelCacheTable::getRelCatEntry(relId2, &relCatEntry2);
            //     printf(" %d |", relCatEntry2.numBlocks);
            // }
            
            printf("\n");
        }
        else
        {
            break;
        }
    }
    return SUCCESS;
}

// Stage 7 - Insert implementation
int Algebra::insert(char relName[ATTR_SIZE], int nAttrs, char record[][ATTR_SIZE])
{
    if(strcmp(relName, "RELATIONCAT") == 0 ||
         (strcmp(relName, "ATTRIBUTECAT") == 0))
    {
        return E_NOTPERMITTED;
    }

    int relId = OpenRelTable::getRelId(relName);
    if(relId == E_RELNOTOPEN)
    {
        return E_RELNOTOPEN;
    }
    
    RelCatEntry relCatEntry;
    RelCacheTable::getRelCatEntry(relId, &relCatEntry);

    if(nAttrs != relCatEntry.numAttrs)
    {
        return E_NATTRMISMATCH;
    }

    Attribute recordValues[nAttrs];

    for(int i = 0; i < nAttrs; i++)
    {
        AttrCatEntry attrCatEntry;
        AttrCacheTable::getAttrCatEntry(relId, i, &attrCatEntry);

        int type = attrCatEntry.attrType;
        if(type == NUMBER)
        {
            if(isNumber(record[i]))
            {
                recordValues[i].nVal = atof(record[i]);
            }
            else
            {
                return E_ATTRTYPEMISMATCH;
            }
        }
        else if(type == STRING)
        {
            strcpy((char *) &(recordValues[i].sVal), record[i]);
        }
    }

    int retVal = BlockAccess::insert(relId, recordValues);
    return retVal;
}

