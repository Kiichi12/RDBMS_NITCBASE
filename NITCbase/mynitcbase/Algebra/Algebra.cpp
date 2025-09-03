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

// // Stage 4 - Select implementation
// int Algebra::select(char srcRel[ATTR_SIZE], char targetRel[ATTR_SIZE], char attr[ATTR_SIZE], int op, char strVal[ATTR_SIZE])
// {
//     int srcRelId = OpenRelTable::getRelId(srcRel);
//     if(srcRelId == E_RELNOTOPEN)
//     {
//         return E_RELNOTOPEN;
//     }

//     AttrCatEntry attrCatEntry;
//     if(AttrCacheTable::getAttrCatEntry(srcRelId, attr, &attrCatEntry) != SUCCESS)
//     {
//         // // printf("Algebra::select: Attribute %s not found in relation %s\n", attr, srcRel);
//         return E_ATTRNOTEXIST;
//     }

//     int attrType = attrCatEntry.attrType;
//     Attribute attrVal;
//     if(attrType == NUMBER)
//     {
//         if(isNumber(strVal))
//         {
//             attrVal.nVal = atof(strVal);
//         }
//         else
//         {
//             return E_ATTRTYPEMISMATCH;
//         }
//     }
//     else if(attrType == STRING)
//     {
//         strcpy(attrVal.sVal, strVal);
//     }

//     RelCacheTable::resetSearchIndex(srcRelId);

//     RelCatEntry relCatEntry;
//     if(RelCacheTable::getRelCatEntry(srcRelId, &relCatEntry) != SUCCESS)
//     {
//         return E_RELNOTEXIST;
//     }

//     // printf("|");
//     for(int i = 0; i < relCatEntry.numAttrs; i++)
//     {
//         AttrCatEntry attrCatEntry;
//         if(AttrCacheTable::getAttrCatEntry(srcRelId, i, &attrCatEntry) != SUCCESS)
//         {
//             return E_ATTRNOTEXIST;
//         }
//         // printf(" %s |", attrCatEntry.attrName);
//     }

//     // // Stage 4 modification - print number of blocks used
    
//     // if(strcmp(relCatEntry.relName, "RELATIONCAT") == 0)
//     // {
//     //     // printf(" #Blocks |");
//     // }

//     // printf("\n");

//     while(true)
//     {
//         // // printf("check1\n");
//         RecId searchRes = BlockAccess::linearSearch(srcRelId, attr, attrVal, op);
//         // // printf("check2\n");
//         if(searchRes.block != -1 && searchRes.slot != -1)
//         {
//             // // printf("check3\n");
//             union Attribute record[relCatEntry.numAttrs];
//             RecBuffer currBlock(searchRes.block);
//             currBlock.getRecord(record, searchRes.slot);
//             // // printf("check4\n");
//             // printf("|");
//             for(int i = 0; i < relCatEntry.numAttrs; i++)
//             {
//                 //check if the record is tring or num

//                 // print the values from the record
//                 // // printf("check5\n");

//                 bool isString = true;
//                 // Check if the first character is printable ASCII (32-126)
//                 if (record[i].sVal[0] < 32 || record[i].sVal[0] > 126) {
//                     isString = false;
//                 }
                
//                 // Check if the string is null-terminated within ATTR_SIZE
//                 bool hasNullTerminator = false;
//                 for (int j = 0; j < ATTR_SIZE; j++) {
//                     if (record[i].sVal[j] == '\0') {
//                         hasNullTerminator = true;
//                         break;
//                     }
//                 }
//                 // // printf("check6\n");
//                 isString = isString && hasNullTerminator;

//                 if(isString)
//                 {
//                     // printf(" %s |", record[i].sVal);
//                 }
//                 else
//                 {
//                     // printf(" %g |", record[i].nVal);
//                 }
//             }

//             // // Stage 4 modification - print number of blocks used 
//             // if(strcmp(relCatEntry.relName, "RELATIONCAT") == 0)
//             // {
//             //     int relId2 = OpenRelTable::getRelId(record[0].sVal);
//             //     RelCatEntry relCatEntry2;
//             //     RelCacheTable::getRelCatEntry(relId2, &relCatEntry2);
//             //     // printf(" %d |", relCatEntry2.numBlocks);
//             // }
            
//             // printf("\n");
//         }
//         else
//         {
//             break;
//         }
//     }
//     return SUCCESS;
// }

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

// Stage 9 - complete Select implementation with project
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
        // // printf("Algebra::select: Attribute %s not found in relation %s\n", attr, srcRel);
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

    RelCatEntry relCatEntry;
    RelCacheTable::getRelCatEntry(srcRelId, &relCatEntry);

    int src_nAttrs = relCatEntry.numAttrs;

    char attr_names[src_nAttrs][ATTR_SIZE];
    int attr_types[src_nAttrs];

    for(int i = 0; i < src_nAttrs; i++)
    {
        AttrCatEntry attrCatEntry;
        AttrCacheTable::getAttrCatEntry(srcRelId, i, &attrCatEntry);

        strcpy(attr_names[i], attrCatEntry.attrName);
        attr_types[i] = attrCatEntry.attrType;
    }

    int ret = Schema::createRel(targetRel, src_nAttrs, attr_names, attr_types);
    if(ret != SUCCESS)
    {
        return ret;
    }
    int targetRelId = OpenRelTable::openRel(targetRel);
    if(targetRelId < 0 || targetRelId >= MAX_OPEN)
    {
        Schema::deleteRel(targetRel);
        return targetRelId;
    }

    Attribute record[src_nAttrs];

    RelCacheTable::resetSearchIndex(srcRelId);
    AttrCacheTable::resetSearchIndex(srcRelId, attr);

    BPlusTree::nOfComp = 0;
    BlockAccess::nOfComp = 0;

    while(true)
    {
        if(BlockAccess::search(srcRelId, record, attr, attrVal, op) != SUCCESS)
        {
            break;
        }
        ret = BlockAccess::insert(targetRelId, record);

        if(ret != SUCCESS)
        {
            Schema::closeRel(targetRel);
            Schema::deleteRel(targetRel);
            return ret;
        }
    }
    int bplusnum = BPlusTree::nOfComp;
    int linearnum = BlockAccess::nOfComp;
    if(linearnum == 0 && bplusnum != 0)
    {
        printf("For BPlusTree Search: ");
        printf("Number of Comparisons: %d\n", BPlusTree::nOfComp);
        BPlusTree::nOfComp = 0;
    }
    else if(bplusnum == 0 && linearnum != 0)
    {
        printf("For Linear Search: ");
        printf("Number of Comparisons: %d\n", BlockAccess::nOfComp);
        BlockAccess::nOfComp = 0;
    }

    // printf("linearnum:%d\nbplusnum:%d\n", linearnum, bplusnum);
    Schema::closeRel(targetRel);
    return SUCCESS;
}

// for seeing the select output without creating a new relation
int Algebra::printout(char srcRel[ATTR_SIZE], char targetRel[ATTR_SIZE], char attr[ATTR_SIZE], int op, char strVal[ATTR_SIZE])
{
    int srcRelId = OpenRelTable::getRelId(srcRel);
    if(srcRelId == E_RELNOTOPEN)
    {
        return E_RELNOTOPEN;
    }

    AttrCatEntry attrCatEntry;
    if(AttrCacheTable::getAttrCatEntry(srcRelId, attr, &attrCatEntry) != SUCCESS)
    {
        // // printf("Algebra::select: Attribute %s not found in relation %s\n", attr, srcRel);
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

    // printf("|");
    for(int i = 0; i < relCatEntry.numAttrs; i++)
    {
        AttrCatEntry attrCatEntry;
        if(AttrCacheTable::getAttrCatEntry(srcRelId, i, &attrCatEntry) != SUCCESS)
        {
            return E_ATTRNOTEXIST;
        }
        // printf(" %s |", attrCatEntry.attrName);
    }

    // // Stage 4 modification - print number of blocks used
    
    // if(strcmp(relCatEntry.relName, "RELATIONCAT") == 0)
    // {
    //     // printf(" #Blocks |");
    // }

    // printf("\n");

    while(true)
    {
        // // printf("check1\n");
        RecId searchRes = BlockAccess::linearSearch(srcRelId, attr, attrVal, op);
        // // printf("check2\n");
        if(searchRes.block != -1 && searchRes.slot != -1)
        {
            // // printf("check3\n");
            union Attribute record[relCatEntry.numAttrs];
            RecBuffer currBlock(searchRes.block);
            currBlock.getRecord(record, searchRes.slot);
            // // printf("check4\n");
            // printf("|");
            for(int i = 0; i < relCatEntry.numAttrs; i++)
            {
                //check if the record is tring or num

                // print the values from the record
                // // printf("check5\n");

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
                // // printf("check6\n");
                isString = isString && hasNullTerminator;

                if(isString)
                {
                    // printf(" %s |", record[i].sVal);
                }
                else
                {
                    // printf(" %g |", record[i].nVal);
                }
            }

            // // Stage 4 modification - print number of blocks used 
            // if(strcmp(relCatEntry.relName, "RELATIONCAT") == 0)
            // {
            //     int relId2 = OpenRelTable::getRelId(record[0].sVal);
            //     RelCatEntry relCatEntry2;
            //     RelCacheTable::getRelCatEntry(relId2, &relCatEntry2);
            //     // printf(" %d |", relCatEntry2.numBlocks);
            // }
            
            // printf("\n");
        }
        else
        {
            break;
        }
    }
    return SUCCESS;
}


int Algebra::project(char srcRel[ATTR_SIZE], char targetRel[ATTR_SIZE])
{
    // printf("Algebra: Projecting all attributes from %s to %s\n", srcRel, targetRel);
    int srcRelId = OpenRelTable::getRelId(srcRel);
    if(srcRelId == E_RELNOTOPEN)
    {
        return E_RELNOTOPEN;
    }
    // printf("Algebra:Projecting all attributes\n");
    RelCatEntry relCatEntry;
    RelCacheTable::getRelCatEntry(srcRelId, &relCatEntry);

    int src_nAttrs = relCatEntry.numAttrs;

    char attrNames[src_nAttrs][ATTR_SIZE];
    int attrTypes[src_nAttrs];
    // printf("Algebra: Checking Source Relation Attributes: ");
    for(int i = 0; i < src_nAttrs; i++)
    {
        AttrCatEntry attrCatEntry;
        AttrCacheTable::getAttrCatEntry(srcRelId, i, &attrCatEntry);
        strcpy(attrNames[i], attrCatEntry.attrName);
        attrTypes[i] = attrCatEntry.attrType;
    }

    int ret = Schema::createRel(targetRel, src_nAttrs, attrNames, attrTypes);
    if(ret != SUCCESS)
    {
        return ret;
    }
    int targetRelId = OpenRelTable::openRel(targetRel);
    if(targetRelId < 0 || targetRelId >= MAX_OPEN)
    {
        Schema::deleteRel(targetRel);  
        return targetRelId;
    }

    RelCacheTable::resetSearchIndex(srcRelId);
    
    // inserting projected records into the target relation
    Attribute record[src_nAttrs];

    // printf("Algebra: Inserting projected records into target relation\n");

    while(true)
    {
        int searchRet = BlockAccess::project(srcRelId, record);
        if(searchRet != SUCCESS)
        {
            break;
        }
        ret = BlockAccess::insert(targetRelId, record);
        if(ret != SUCCESS)
        {
            Schema::closeRel(targetRel);
            Schema::deleteRel(targetRel);
            return ret;
        }
    }

    Schema::closeRel(targetRel);
    return SUCCESS;
}

int Algebra::project(char srcRel[ATTR_SIZE], char targetRel[ATTR_SIZE], int tar_nAttrs, char tar_Attrs[][ATTR_SIZE])
{
    int srcRelId = OpenRelTable::getRelId(srcRel);
    if(srcRelId == E_RELNOTOPEN)
    {
        return E_RELNOTOPEN;
    }
    // printf("Algebra:Projecting  specific attributes: ");
    // for(int i = 0; i < tar_nAttrs; i++)
    // {
    //     // printf(" %s |", tar_Attrs[i]);
    // }
    // printf("\n");
    RelCatEntry relCatEntry;
    RelCacheTable::getRelCatEntry(srcRelId, &relCatEntry);

    int attrOffset[tar_nAttrs];
    int attrTypes[tar_nAttrs];

    int src_nAttrs = relCatEntry.numAttrs;

    for(int i = 0; i < tar_nAttrs; i++)
    {
        AttrCatEntry attrCatEntry;
        int ret = AttrCacheTable::getAttrCatEntry(srcRelId, tar_Attrs[i], &attrCatEntry);
        if(ret != SUCCESS)
        {
            return ret;
        }
        attrOffset[i] = attrCatEntry.offset;
        attrTypes[i] = attrCatEntry.attrType;
    }
    // printf("Algebra: Specific Attribute Offsets: ");
    // for(int i = 0; i < tar_nAttrs; i++)
    // {
    //     // printf(" %d |", attrOffset[i]);
    // }
    // printf("\n");
    int ret = Schema::createRel(targetRel, tar_nAttrs, tar_Attrs, attrTypes);
    if(ret != SUCCESS)
    {
        return ret;
    }
    int targetRelId = OpenRelTable::openRel(targetRel);
    if(targetRelId < 0 || targetRelId >= MAX_OPEN)
    {
        Schema::deleteRel(targetRel);  
        return targetRelId;
    }
    // printf("Algebra: Target Relation ID: %d\n", targetRelId);

    RelCacheTable::resetSearchIndex(srcRelId);
    // inserting projected records into the target relation
    Attribute record[src_nAttrs];

    while(BlockAccess::project(srcRelId, record) == SUCCESS)
    {
        Attribute proj_Record[tar_nAttrs];
        for(int i = 0; i < tar_nAttrs; i++)
        {
            proj_Record[i] = record[attrOffset[i]];
        }

        ret = BlockAccess::insert(targetRelId, proj_Record);
        if(ret != SUCCESS)
        {
            Schema::closeRel(targetRel);
            Schema::deleteRel(targetRel);
            return ret;
        }
    }
    // printf("Algebra: Projection completed successfully\n");
    Schema::closeRel(targetRel);
    return SUCCESS;
}

