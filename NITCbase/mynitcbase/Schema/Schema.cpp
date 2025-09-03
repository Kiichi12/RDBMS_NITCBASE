#include "Schema.h"
#include <iostream> // for verification
#include <cmath>
#include <cstring>


// // Stage 5

// int Schema::openRel(char relName[ATTR_SIZE]) {
//   int ret = OpenRelTable::openRel(relName);

//   // the OpenRelTable::openRel() function returns the rel-id if successful
//   // a valid rel-id will be within the range 0 <= relId < MAX_OPEN and any
//   // error codes will be negative

//   if(ret >= 0)
//   {
//     return SUCCESS;
//   }

//   //otherwise it returns an error message
//   return ret;
// }

// int Schema::closeRel(char relName[ATTR_SIZE]) {
//   if (strcmp(relName, RELCAT_RELNAME) == 0 || 
//       strcmp(relName, ATTRCAT_RELNAME) == 0) {
//     return E_NOTPERMITTED;
//   }

//   // this function returns the rel-id of a relation if it is open or
//   // E_RELNOTOPEN if it is not. we will implement this later.
//   int relId = OpenRelTable::getRelId(relName);

//   if (relId == E_RELNOTOPEN) {
//     return E_RELNOTOPEN;
//   }

//   return OpenRelTable::closeRel(relId);
// }



// // Stage 6

int Schema::openRel(char relName[ATTR_SIZE]) {
  int ret = OpenRelTable::openRel(relName);

  // the OpenRelTable::openRel() function returns the rel-id if successful
  // a valid rel-id will be within the range 0 <= relId < MAX_OPEN and any
  // error codes will be negative

  if(ret >= 0)
  {
    return SUCCESS;
  }

  //otherwise it returns an error message
  return ret;
}

int Schema::closeRel(char relName[ATTR_SIZE]) {
  if (strcmp(relName, RELCAT_RELNAME) == 0 || 
      strcmp(relName, ATTRCAT_RELNAME) == 0) {
    return E_NOTPERMITTED;
  }

  // this function returns the rel-id of a relation if it is open or
  // E_RELNOTOPEN if it is not.
  int relId = OpenRelTable::getRelId(relName);

  if (relId == E_RELNOTOPEN) {
    return E_RELNOTOPEN;
  }

  return OpenRelTable::closeRel(relId);
}

// Stage 6 - for writeback

int Schema::renameRel(char oldRelName[ATTR_SIZE], char newRelName[ATTR_SIZE])
{
  if(strcmp(oldRelName, RELCAT_RELNAME) == 0 ||
     strcmp(oldRelName, ATTRCAT_RELNAME) == 0 ||
     strcmp(newRelName, RELCAT_RELNAME) == 0 ||
     strcmp(newRelName, ATTRCAT_RELNAME) == 0)
  {
    return E_NOTPERMITTED;
  }

  int relId = OpenRelTable::getRelId(oldRelName);
  if(relId > 0 && relId < MAX_OPEN)
  {
    return E_RELOPEN;
  }

  int retVal = BlockAccess::renameRelation(oldRelName, newRelName);
  return retVal;
}

int Schema::renameAttr(char relName[ATTR_SIZE], char oldAttrName[ATTR_SIZE], char newAttrName[ATTR_SIZE])
{
  if(strcmp(relName, RELCAT_RELNAME) == 0 ||
     strcmp(oldAttrName, ATTRCAT_RELNAME) == 0 ||
     strcmp(relName, ATTRCAT_RELNAME) == 0 ||
     strcmp(oldAttrName, RELCAT_RELNAME) == 0)
  {
    return E_NOTPERMITTED;
  }

  int relId = OpenRelTable::getRelId(relName);
  if(relId != E_RELNOTOPEN)
  {
    return E_RELOPEN;
  }

  int retVal = BlockAccess::renameAttribute(relName, oldAttrName, newAttrName);

  return retVal;

}

int Schema::createRel(char relName[], int nAttrs, char attrs[][ATTR_SIZE], int attrTypes[])
{
  union Attribute relNameAsAttribute;

  strcpy(relNameAsAttribute.sVal, relName);

  RecId targetRecId;

  // int relId = OpenRelTable::getRelId(relName);

  RelCacheTable::resetSearchIndex(RELCAT_RELID);
  
  targetRecId = BlockAccess::linearSearch(RELCAT_RELID, RELCAT_ATTR_RELNAME, relNameAsAttribute, EQ);
  if(targetRecId.block != -1 && targetRecId.slot != -1)
  {
    return E_RELEXIST;
  }

  for(int i = 0; i < nAttrs; i++)
  {
    for(int j = i+1; j < nAttrs; j++)
    {
      if(strcmp(attrs[i], attrs[j]) == 0)
      {
        return E_DUPLICATEATTR;
      }
    }
  }

  Attribute record[RELCAT_NO_ATTRS];
  strcpy(record[RELCAT_REL_NAME_INDEX].sVal, relName);
  record[RELCAT_NO_ATTRIBUTES_INDEX].nVal = nAttrs;
  record[RELCAT_NO_RECORDS_INDEX].nVal = 0;
  record[RELCAT_FIRST_BLOCK_INDEX].nVal = -1; // no blocks yet
  record[RELCAT_LAST_BLOCK_INDEX].nVal = -1; // no blocks yet
  record[RELCAT_NO_SLOTS_PER_BLOCK_INDEX].nVal = floor((2016*1.00) / (16*nAttrs + 1)); // (number of slots is calculated as specified in the physical layer docs)

  int retval = BlockAccess::insert(RELCAT_RELID, record);
  
  if(retval != SUCCESS)
  {
    return retval;
  }

  for(int i = 0; i < nAttrs; i++)
  {
    Attribute attrCatRecord[ATTRCAT_NO_ATTRS];
    strcpy(attrCatRecord[ATTRCAT_REL_NAME_INDEX].sVal, relName);
    strcpy(attrCatRecord[ATTRCAT_ATTR_NAME_INDEX].sVal, attrs[i]);
    attrCatRecord[ATTRCAT_ATTR_TYPE_INDEX].nVal = attrTypes[i];
    attrCatRecord[ATTRCAT_PRIMARY_FLAG_INDEX].nVal = -1;
    attrCatRecord[ATTRCAT_ROOT_BLOCK_INDEX].nVal = -1; // no blocks yet
    attrCatRecord[ATTRCAT_OFFSET_INDEX].nVal = i;
    // print the record for verification
    // printf("Creating attribute %s of type %d for relation %s\n", attrs[i], attrTypes[i], relName);
    // printf("AttrType: %f, AttrName: %s, RelName: %s, PrimaryFlag: %f, RootBlock: %f, Offset: %f\n",attrCatRecord[ATTRCAT_ATTR_TYPE_INDEX].nVal,attrCatRecord[ATTRCAT_ATTR_NAME_INDEX].sVal, attrCatRecord[ATTRCAT_REL_NAME_INDEX].sVal,attrCatRecord[ATTRCAT_PRIMARY_FLAG_INDEX].nVal, attrCatRecord[ATTRCAT_ROOT_BLOCK_INDEX].nVal, attrCatRecord[ATTRCAT_OFFSET_INDEX].nVal);
    retval = BlockAccess::insert(ATTRCAT_RELID, attrCatRecord);
    
    if(retval != SUCCESS)
    {
      // if we fail to insert an attribute, we should delete the relation
      // we just created, so that the database is not left in an inconsistent state
      Schema::deleteRel(relName);
      return E_DISKFULL;
    }
  }
  return SUCCESS;
}

int Schema::deleteRel(char relName[ATTR_SIZE])
{
  if(strcmp(relName, RELCAT_RELNAME) == 0 || 
     strcmp(relName, ATTRCAT_RELNAME) == 0)
  {
    return E_NOTPERMITTED;
  }
  int relId = OpenRelTable::getRelId(relName);
  if(relId != E_RELNOTOPEN)
  {
    return E_RELOPEN;
  }
  // printf("Deleting relation %s\ngoing to block access\n", relName);
  int retVal = BlockAccess::deleteRelation(relName);

  return retVal;
  // the only error that should be returned from deleteRelation() is E_RELNOTEXIST.
}

//Stage-11
int Schema::createIndex(char relName[ATTR_SIZE],char attrName[ATTR_SIZE])
{
  
  if(strcmp(relName, RELCAT_RELNAME) == 0 || strcmp(relName, ATTRCAT_RELNAME) == 0)
  {
    return E_NOTPERMITTED;
  }

  int relId = OpenRelTable::getRelId(relName);

  if (relId == E_RELNOTOPEN)
      return E_RELNOTOPEN;

  return BPlusTree::bPlusCreate(relId, attrName);
}

int Schema::dropIndex(char * relName, char * attrName)
{
  if (strcmp(relName, RELCAT_RELNAME) == 0 || strcmp(relName, ATTRCAT_RELNAME) == 0)
    return E_NOTPERMITTED;

  int relId = OpenRelTable::getRelId(relName);

  if (relId == E_RELNOTOPEN)
    return E_RELNOTOPEN;

  AttrCatEntry attrCatEntry;
  if(AttrCacheTable::getAttrCatEntry(relId, attrName, &attrCatEntry) != SUCCESS)
    return E_ATTRNOTEXIST;

  int rootBlock = attrCatEntry.rootBlock;

  if(rootBlock == -1)
    return E_NOINDEX;

  BPlusTree::bPlusDestroy(rootBlock);

  attrCatEntry.rootBlock = -1;
  AttrCacheTable::setAttrCatEntry(relId, attrName, &attrCatEntry);

  return SUCCESS;
}

