```
Before rotation
   |
   x
 /   \
a      y
     /   \
     b    c
After Rotation
       y
     /   \
   x      c
 /   \
a      b
```
As we can see three links are conserned.
1. x, and its parent.
2. x and its right child (y).
3. x's right child (y) and it's (y's) left child

1. Update the parents of y,x,b to x->parent,y,x
2. update respective child relations
