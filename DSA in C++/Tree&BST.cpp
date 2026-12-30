#include <iostream>
#include <bits/stdc++.h>

using namespace std;
struct Node
{
    int data;
    struct Node *right;
    struct Node *left;

    Node(int data1)
    {
        data = data1;
        right = left = nullptr;
    }
};

// Explain by chat gpt and tell time complexity

class TreeTraversal
{

    // Preorder me root left right hota hai lekin stack se banane ke liye ulta karna karna padega isliye root right left hai
    vector<int> PreorderTreeTraversalIterative(Node *root)
    {
        vector<int> preorder;
        if (root == NULL)
            return preorder;

        stack<Node *> st;
        st.push(root);
        while (!st.empty())
        {
            root = st.top();
            st.pop();
            preorder.push_back(root->data);
            if (root->right != NULL)
                st.push(root->right); // Right is done before because it stack and we left to pop first so we will push it later
            if (root->left != NULL)
                st.push(root->left);
        }
        return preorder;
    }

    vector<int> InorderTreeTraversalIterative(Node *root)
    {
        stack<Node *> st;
        Node *node = root;
        vector<int> inorder;
        while (node != NULL || !st.empty())
        {
            if (node != NULL)
            {
                st.push(node);
                node = node->left;
            }
            else
            {
                if (st.empty())
                    break;
                node = st.top();
                st.pop();
                inorder.push_back(node->data);
                node = node->right;
            }
        }
        return inorder;
    }

    // Postorder me left right root hota hai lekin stack se banane ke liye ulta karna karna padega isliye left right root hai
    vector<int> PostorderTreeTraversalIterative(Node *root)
    {
        vector<int> postorder;
        if (root == NULL)
            return postorder;

        stack<Node *> st1, st2;
        st1.push(root);

        while (!st1.empty())
        {
            Node *node = st1.top();
            st1.pop();
            st2.push(node);

            if (node->left != NULL)
                st1.push(node->left);

            if (node->right != NULL)
                st1.push(node->right);
        }

        while (!st2.empty())
        {
            postorder.push_back(st2.top()->data);
            st2.pop();
        }
        return postorder;
    }

    void PreorderTreeTraversalRecursive /*Root Left Right*/ (Node *root)
    {
        if (root == NULL)
            return;
        cout << root->data << " ";
        PreorderTreeTraversalRecursive(root->left);
        PreorderTreeTraversalRecursive(root->right);
    }

    void InorderTreeTraversalRecursive(Node *root) /*Left Root Right*/
    {
        if (root == NULL)
            return;
        InorderTreeTraversalRecursive(root->left);
        cout << root->data << " ";
        InorderTreeTraversalRecursive(root->right);
    }

    void PostorderTreeTraversalRecursive /*Left Right Root*/ (Node *root)
    {
        if (root == NULL)
            return;
        PostorderTreeTraversalRecursive(root->left);
        PostorderTreeTraversalRecursive(root->right);
        cout << root->data << " ";
    }

    vector<int> PostOrderTraversal2Stack(Node *root)
    {
        vector<int> ans;
        if (root == NULL)
            return ans;
        stack<Node *> st1, st2;
        st1.push(root);

        while (!st1.empty())
        {
            root = st1.top();
            st1.pop();
            st2.push(root);
            if (root->left != NULL)
                st1.push(root->left); // instead of ans we push it in st2
            if (root->right != NULL)
                st1.push(root->right);
        }
        while (!st2.empty())
        {
            root = st2.top();
            st2.pop();
            ans.push_back(root->data);
        }
        return ans;
    }

    vector<int> PostOrderTraversal1Stack(Node *root)
    {
        vector<int> ans;
        if (root == NULL)
            return ans;
        stack<Node *> st;
        Node *curr = root;

        while (!st.empty())
        {
            if (curr != NULL)
            {
                st.push(curr);
                curr = curr->left;
            }
            else
            {
                Node *temp = st.top()->right;
                if (temp == NULL)
                {
                    temp = st.top()->right;
                    st.pop();
                    ans.push_back(temp->data);
                    while (!st.empty() && temp == st.top()->right)
                    {
                        temp = st.top();
                        st.pop();
                        ans.push_back(temp->data);
                    }
                }
                else
                    curr = temp;
            }
        }
        return ans;
    }

    vector<int> Pre_Post_In_Order_in_1_Traversal(Node *root)
    {
        if (root == NULL)
            return;

        vector<int> preorder;
        vector<int> postorder;
        vector<int> inorder;

        stack<pair<Node *, int>> st;
        st.push({root, 1});

        while (!st.empty())
        {
            auto it = st.top();
            st.pop();

            // for preorder
            if (it.second == 1)
            {
                preorder.push_back(it.first->data);
                it.second++;
                st.push(it);

                if (it.first->left != NULL)
                    st.push({it.first->left, 1});
            }

            // for inorder
            else if (it.second == 2)
            {
                inorder.push_back(it.first->data);
                it.second++;
                st.push(it);

                if (it.first->right != NULL)
                    st.push({it.first->right, 1});
            }

            // for postorder
            else
            {
                postorder.push_back(it.first->data);
            }
        }
    }
};

class MORRIS_INORDER_TRAVERSAL
{
private:
    Node *InorderPredecessor(Node *root)
    {
        Node *IP = root->left;
        while (IP->right && IP->right != root)
        {
            IP = IP->right;
        }
        return IP;
    }

public:
    vector<int> inorderTraversal(Node *root)
    {
        vector<int> ans;
        Node *curr = root; // current as root

        while (curr != NULL)
        {

            // Case 1: No left child hence no left subtree so now print root ie current node and move right
            if (curr->left == nullptr)
            {
                ans.push_back(curr->data);
                curr = curr->right;
            }

            // Case 2: Left subtree exists
            else
            {
                // Find inorder predecessor ie rightmost node in left subtree
                Node *IP = InorderPredecessor(curr);

                // If IP ka right is null ie no thread created
                if (IP->right == nullptr)
                {
                    IP->right = curr;  // Create temporary thread
                    curr = curr->left; // Move to left subtree
                }

                // If IP ka right is not null ie thread is created
                else
                {
                    IP->right = nullptr;       // Remove thread (restore tree)
                    ans.push_back(curr->data); // Print after completing left
                    curr = curr->right;        // Move to right subtree
                }
            }
        }
        return ans;
    }
};

class MORRIS_PREORDER_TRAVERSAL
{
private:
    Node *InorderPredecessor(Node *root)
    {
        Node *IP = root->left;
        while (IP->right && IP->right != root)
        {
            IP = IP->right;
        }
        return IP;
    }

public:
    vector<int> preorderTraversal(Node *root)
    {
        vector<int> ans;
        Node *curr = root; // current as root

        while (curr != NULL)
        {

            // Case 1: No left child hence no left subtree so now print root ie current node and move right
            if (curr->left == nullptr)
            {
                ans.push_back(curr->data);
                curr = curr->right;
            }

            // Case 2: Left subtree exists
            else
            {
                // Find inorder predecessor ie rightmost node in left subtree
                Node *IP = InorderPredecessor(curr);

                // If IP ka right is null ie no thread created
                if (IP->right == nullptr)
                {
                    ans.push_back(curr->data); // Print before going left
                    IP->right = curr;          // Create temporary thread
                    curr = curr->left;         // Move to left subtree
                }

                // If IP ka right is not null ie thread is created
                else
                {
                    IP->right = nullptr; // Remove thread (restore tree)
                    curr = curr->right;  // Move to right subtree
                }
            }
        }
        return ans;
    }
};

Node *inorderSuccessor(Node *root, Node *target)
{
    Node *succ = nullptr;
    Node *curr = root;

    while (curr != NULL)
    {
        if (target->data < curr->data)
        { // If target is less than curr then move left and its prev is successor
            succ = curr;
            curr = curr->left;
        }
        else
        { // If target is less than curr then move right
            curr = curr->right;
        }
    }
    return succ;
}

Node *inorderPredecessor(Node *root, Node *target)
{
    Node *pred = nullptr;
    Node *curr = root;

    while (curr != NULL)
    { // If target is more than curr then move left and its prev is successor
        if (target->data > curr->data)
        {
            pred = curr;
            curr = curr->right;
        }
        else
        { // If target is less than curr then move right
            curr = curr->left;
        }
    }
    return pred;
}

Node *SearchinBST(Node *root, int val)
{
    while (root != NULL && root->data != val) // while (root->data != val && root != NULL) is wrong because you are dereferencing root before checking if it is NULL. That is undefined behavior and will crash.
    {
        if (root->data < val)
            root = root->right;
        else
            root = root->left;
    }
    return root;
}

Node *insertIntoBST(Node *root, int val)
{
    if (root == nullptr)
        return new Node(val);

    if (val < root->data)
        root->left = insertIntoBST(root->left, val);
    else
        root->right = insertIntoBST(root->right, val);

    return root;
}

Node *deleteNode(Node *root, int key)
{
    if (root == NULL)
        return NULL;

    if (root->data > key) root->left = deleteNode(root->left, key);
    else if (root->data < key) root->right = deleteNode(root->right, key);
    else
    {
        if (root->left == NULL) return root->right;
        else if (root->right == NULL) return root->left;
        else
        {
            Node *temp = root->right;
            while (temp->left != NULL) temp = temp->left;
            root->data = temp->data;
            root->right = deleteNode(root->right, temp->data);
        }
    }
    return root;
}

int floorinBST(Node *root, int key)
{
    int floor = -1;
    if (root->data == key)
    {
        floor = root->data;
        return floor;
    }

    if (root->data < key)
    {
        floor = root->data;
        root = root->right;
    }
    else
    {
        root = root->left;
    }
    return floor;
}

class PATH_TO_LEAF
{
private:
    bool getPath(Node *root, vector<int> &path, int key)
    {
        if (!root)
            return false;

        path.push_back(root->data);

        if (root->data == key)
            return true;

        if (getPath(root->left, path, key) || getPath(root->right, path, key))
            return true;

        path.pop_back();
        return false;
    }

public:
    vector<int> pathtoLeaf(Node *root, int key)
    {
        vector<int> path;
        if (!root)
            return path;

        getPath(root, path, key);
        return path;
    }
};

int main()
{
    return 0;
}