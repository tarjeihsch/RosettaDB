#include "Database.h"

#include <string.h>

//static void InsertInternalNodeRecursive(FNode* History[8], size_t Depth, const char* PromoteKey)
//{
//    FNode* Wrapper = History[Depth];
//    FInternalNode* Node = (FInternalNode*)Wrapper->Data;
//    
//    if (Node->KeyCount == MAX_KEYS)
//    {
//        // This internal node has reached max capacity. We must split this internal node.
//        // Pass the promote key to the node above. 
//        InsertInternalNodeRecursive(History, Depth - 1, PromoteKey);
//    }
//}

static void FindSlot(FNode* Node, const char* Key, FNode** History, int* Depth)
{
    while (Node->Type == NT_Internal)
    {
        History[*Depth] = Node;

        FInternalNode* InternalNode = (FInternalNode*)Node;
        int Position = 0;
        while (Position < InternalNode->KeyCount && strcmp(Key, InternalNode->Key[Position]) > 0)
        {
            Position++;
        }
    
        Node = InternalNode->Children[Position];

        (*Depth)++;

        if (Node->Type == NT_Leaf)
        {
            break;
        }
    }

    History[*Depth] = Node;
}

static void InsertKey(FInternalNode* Node, const char* Key, const char* Value)
{
    int Position = 0;
    while (Position < Node->KeyCount && strcmp(Key, Node->Key[Position]) > 0)
    {
        Position++;
    }

    for (int Index = Node->KeyCount; Index > Position; Index--)
    {
        strcpy(Node->Key[Index], Node->Key[Index - 1]);
    }

    strncpy(Node->Key[Position], Key, KEY_LENGTH);

    Node->KeyCount++;
}


static void InsertKeyValue(FLeafNode* Node, const char* Key, const char* Value)
{
    int Position = 0;
    while (Position < Node->KeyCount && strcmp(Key, Node->Key[Position]) > 0)
    {
        Position++;
    }

    for (int Index = Node->KeyCount; Index > Position; Index--)
    {
        strcpy(Node->Key[Index], Node->Key[Index - 1]);
        strcpy(Node->Value[Index], Node->Value[Index - 1]);
    }

    strncpy(Node->Key[Position], Key, KEY_LENGTH);
    strncpy(Node->Value[Position], Value, VALUE_LENGTH);

    Node->KeyCount++;
}

static FNode* SplitLeaf(FNode** History, int Depth, FNode* LeftNode, char** NewKey)
{
    FNode* RightNode = CreateLeafNode();

    FLeafNode* Left = (FLeafNode*)LeftNode->Data;
    FLeafNode* Right = (FLeafNode*)RightNode->Data;

    int Median = Left->KeyCount / 2;  // Middle key
    *NewKey = Left->Key[Median];  // This key goes up to the parent

    // Move the second half of keys and values to the right node
    for (int i = Median; i < Left->KeyCount; i++)
    {
        strcpy(Right->Key[i - Median], Left->Key[i]);
        strcpy(Right->Value[i - Median], Left->Value[i]);
    }

    Right->KeyCount = Left->KeyCount - Median;
    Left->KeyCount = Median;

    // Link the new leaf to the right
    RightNode->Next = LeftNode->Next;
    LeftNode->Next = RightNode;

    return RightNode;
}

static FNode* SplitInternalNode(FNode** History, int Depth, FNode* LeftNode, char** NewKey)
{
    FInternalNode* Left = (FInternalNode*)LeftNode->Data;
    FNode* RightNode = CreateInternalNode();
    FInternalNode* Right = (FInternalNode*)RightNode->Data;

    int Median = Left->KeyCount / 2;
    *NewKey = Left->Key[Median];  // Promote this key to the parent

    // Move second half of keys to the right node
    for (int i = Median + 1; i < Left->KeyCount; i++)
    {
        strcpy(Right->Key[i - (Median + 1)], Left->Key[i]);
        Right->Children[i - (Median + 1)] = Left->Children[i];
    }
    Right->Children[Left->KeyCount - (Median + 1)] = Left->Children[Left->KeyCount];

    Right->KeyCount = Left->KeyCount - (Median + 1);
    Left->KeyCount = Median; // Parent takes the Median key

    return RightNode;
}

static void InsertIntoParent(FTree* Tree, FNode** History, int Depth, const char* Key, FNode* RightNode)
{
    if (Depth == 0)
    {
        // The root is full, create a new root
        FNode* NewRoot = CreateInternalNode();
        FInternalNode* RootInternal = (FInternalNode*)NewRoot->Data;

        strncpy(RootInternal->Key[0], Key, KEY_LENGTH);
        RootInternal->Key[0][KEY_LENGTH - 1] = '\0';  // Ensure null termination
        RootInternal->Children[0] = History[0];
        RootInternal->Children[1] = RightNode;
        RootInternal->KeyCount = 1;

        Tree->Root = NewRoot;
        return;
    }

    FInternalNode* Parent = (FInternalNode*)History[Depth - 1]->Data;
    
    if (Parent->KeyCount < MAX_KEYS)
    {
        InsertKey(Parent, Key, NULL);
        Parent->Children[Parent->KeyCount] = RightNode;
    }
    else
    {
        // Split the parent node
        char* NewKey;
        FNode* NewRightNode = SplitInternalNode(History, Depth - 1, History[Depth - 1], &NewKey);
        
        // Insert new key into the parent (after splitting)
        InsertIntoParent(Tree, History, Depth - 1, NewKey, NewRightNode);
    }
}

void Insert(FTree* Tree, const char* Key, const char* Value)
{
    int Depth = 0; // Depth at 0 is at root level.
    FNode* History[8];
    memset(History, 0, sizeof(FNode*) * 8);

    FindSlot(Tree->Root, Key, History, &Depth);
    
    FLeafNode* LeafNode = (FLeafNode*)History[Depth]->Data;
    
    if (LeafNode->KeyCount < MAX_KEYS)
    {
        InsertKeyValue(LeafNode, Key, Value);
    }
    else
    {
        char* NewKey;
        FNode* RightNode = SplitLeaf(History, Depth, History[Depth], &NewKey);

        InsertIntoParent(Tree, History, Depth, NewKey, RightNode);
    }
}
