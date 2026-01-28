#ifndef DATABASE_H
#define DATABASE_H

#include <stdlib.h>
#include <string.h>

#define DEGREE 3  // The order of the B+ Tree
#define MAX_KEYS (2 * DEGREE - 1)  // Ensures correct max key count
#define MAX_CHILDREN (2 * DEGREE)  // Ensures correct max child count

#define KEY_LENGTH 32
#define VALUE_LENGTH 64

typedef enum ENodeType
{
    NT_Internal,
    NT_Leaf
} ENodeType;

typedef struct FNode
{
    ENodeType                   Type;
    void*                       Data;
    struct FNode*                      Next;
} FNode;

typedef struct FLeafNode
{
    int                         KeyCount;
    char                        Key                 [MAX_KEYS][KEY_LENGTH];
    char                        Value               [MAX_KEYS][KEY_LENGTH];
} FLeafNode;

typedef struct FInternalNode
{
    int                         KeyCount;
    char                        Key                 [MAX_KEYS][KEY_LENGTH];
    FNode*                      Children            [MAX_CHILDREN];
} FInternalNode;

typedef struct FTree
{
    FNode* Root;
} FTree;

static FNode* CreateInternalNode()
{
    FNode* Node = (FNode*)malloc(sizeof(FNode));
    FInternalNode* InternalNode = (FInternalNode*)malloc(sizeof(FInternalNode));
    memset(Node, 0, sizeof(FNode));
    memset(InternalNode, 0, sizeof(FInternalNode));
    Node->Type = NT_Internal;
    Node->Data = InternalNode;
    return Node;
}

static FNode* CreateLeafNode()
{
    FNode* Node = (FNode*)malloc(sizeof(FNode));
    FLeafNode* LeafNode = (FLeafNode*)malloc(sizeof(FLeafNode));
    memset(Node, 0, sizeof(FNode));
    memset(LeafNode, 0, sizeof(FLeafNode));
    Node->Type = NT_Leaf;
    Node->Data = LeafNode;
    return Node;
}

void Init();
void Shutdown();

void Insert(FTree* Tree, const char* Key, const char* Value);
void Update(FTree* Tree, const char* Key, const char* Value);
void Delete(FTree* Tree, const char* Key);

#endif 