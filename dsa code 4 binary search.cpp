class Node: 
    def __init__(self, data): 
        self.data = data 
        self.left = None 
        self.right = None 
class BST: 
    def __init__(self): 
        self.root = None 
    # Insert node 
    def insert(self, root, key): 
        if root is None: 
            return Node(key) 
        if key < root.data: 
            root.left = self.insert(root.left, key) 
        elif key > root.data: 
            root.right = self.insert(root.right, key) 
        else: 
            print(f"Duplicate {key} ignored") 
        return root 
    # Search node 
    def search(self, root, key): 
        if root is None: 
            return None 
        if key == root.data: 
            return root 
        elif key < root.data: 
            return self.search(root.left, key) 
        else: 
            return self.search(root.right, key) 
    # Find minimum (for deletion)
    def minValueNode(self, node): 
        current = node 
        while current.left is not None: 
            current = current.left 
        return current 
    # Delete node 
    def delete(self, root, key): 
        if root is None: 
            return root 
        if key < root.data: 
            root.left = self.delete(root.left, key) 
        elif key > root.data: 
            root.right = self.delete(root.right, key) 
        else: 
            if root.left is None: 
                return root.right 
            elif root.right is None: 
                return root.left 
            temp = self.minValueNode(root.right) 
            root.data = temp.data 
            root.right = self.delete(root.right, temp.data) 
        return root 
    # Traversals 
    def inorder(self, root): 
        return self.inorder(root.left) + [root.data] + self.inorder(root.right) if root else [] 
    def preorder(self, root): 
        return [root.data] + self.preorder(root.left) + self.preorder(root.right) if root else [] 
    def postorder(self, root): 
        return self.postorder(root.left) + self.postorder(root.right) + [root.data] if root else [] 
    # Height of tree 
    def height(self, root): 
        if root is None: 
            return 0 
        return 1 + max(self.height(root.left), self.height(root.right)) 
    # Mirror image 
    def mirror(self, root): 
        if root: 
            root.left, root.right = root.right, root.left 
            self.mirror(root.left) 
            self.mirror(root.right) 
    # Copy tree 
    def copyTree(self, root): 
        if root is None: 
            return None 
        new_root = Node(root.data) 
        new_root.left = self.copyTree(root.left) 
        new_root.right = self.copyTree(root.right) 
        return new_root 
    # Display parent-child nodes
    def displayParentChild(self, root): 
        if root: 
            left = root.left.data if root.left else None 
            right = root.right.data if root.right else None 
            print(f"Parent: {root.data}, Left: {left}, Right: {right}") 
            self.displayParentChild(root.left) 
            self.displayParentChild(root.right) 
    # Display leaf nodes 
    def displayLeafNodes(self, root): 
        if root: 
            if not root.left and not root.right: 
                print(root.data, end=' ') 
            self.displayLeafNodes(root.left) 
            self.displayLeafNodes(root.right) 
    # Level-wise traversal 
    def levelOrder(self, root): 
        if not root: 
            return 
        queue = [root] 
        while queue: 
            node = queue.pop(0) 
            print(node.data, end=' ') 
            if node.left: queue.append(node.left) 
            if node.right: queue.append(node.right) 
        print() 
# --- Driver Code --- 
bst = BST() 
root = None 
# Insert nodes 
nodes = [50, 30, 70, 20, 40, 60, 80, 70] # includes duplicate 70 
for n in nodes: 
    root = bst.insert(root, n) 
print("Inorder Traversal:", bst.inorder(root)) 
print("Preorder Traversal:", bst.preorder(root)) 
print("Postorder Traversal:", bst.postorder(root)) 
print("Height of tree:", bst.height(root)) 
# Search 
key = 40 
found = bst.search(root, key) 
print(f"Search {key}:", "Found" if found else "Not Found") 
# Delete 
root = bst.delete(root, 20) 
print("Inorder after deleting 20:", bst.inorder(root)) 
# Mirror 
bst.mirror(root) 
print("Inorder of Mirror Tree:", bst.inorder(root)) 
bst.mirror(root) # restore original 
# Copy 
copy_root = bst.copyTree(root) 
print("Inorder of Copy Tree:", bst.inorder(copy_root)) 
# Parent-Child 
print("Parent-Child Nodes:") 
bst.displayParentChild(root) 
# Leaf Nodes 
print("Leaf Nodes:", end=' ') 
bst.displayLeafNodes(root) 
print() 
# Level-wise 
print("Level-wise Traversal:", end=' ') 
bst.levelOrder(root) 