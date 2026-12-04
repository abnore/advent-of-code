
#...#
.....
#.#.#
.....
#.#.#

Single buffer.

#.#.#.....#.#.#.....#.#.#

Scan each line. If seeing a #, we are a possible square.
count to the next one, and then for each . we count, we need
to skip the same amount of columns. If the pattern repeats
we are in a square. Count and move on.

We need two states. start, found

          111111111122222
0123456789012345678901234
#...#.....#...#.....#...#
0   4    10  14     20   24


.#.#. .#...  .....  ...#.
..... ...#.  .....  .#...
.#.#. #....  .....  ....#
..... ..#..  .....  ..#..
..... .....  .....  .....

.#...
...#.
#....
..#..
.....

7x7 for example
    012      x,y
....#.. 0   (4,0)
....|.. 1
#...|.. 2
....|.. 3
....|.# 4   (6,4) 4*dim + x => 6-4 to the right, 4-0 down (2,4) vector
....|.. 5
..#.|.. 6
0123456

....#..
.......
#......
.......
......#
.......
..#....


Lets break out the linear algebra... we need a corresponding vector to be
at 90 degrees to the current one, and also, due to being square. the length
as to be the same. And if both parts are equal, the lengths are the same
90 degrees is flipping the x and y, and going the other way. The vector
product should be 0 if they are to be 90 degrees.

In this ex we go right 2 and down 4, so 90 degrees is left 4 and also down
2. then contnue left 2 up 4, then up 2 right 4.

So when we loop and find, we check the correspondiong 3 vectors!!

Since we always start top left, the first vector is the one we loop over.
The two others are alway the inverse relationship to the first vector.

First we flip x and y, and x direction for the second vector.
Then we flip x and y again

1. coordinate is (x,y)
1.vec =>  (x2-x1, y2-y1) > call those a,b
2.vec =>  (b,-a)
3.vec =>  (-a,-b)

We dont have to check the 4th vector, if these 3 is right, then we have to
have a square.

1.vec = (x2-x1, y2-y1)
2.vec = we use what we know the vector is to find the coord

we have to use inner loop mechanics, we call it dx and dy, delta x and y.
That is the difference from points to point.
In 90 degrees, x becomes y, and y becomes -x etc..


