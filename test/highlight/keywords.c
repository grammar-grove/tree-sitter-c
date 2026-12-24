#include <stdlib.h>
// ^ keyword
//        ^ string

#include "something.h"
//        ^ string

int keywords(int x) {
  typeof(x) y = _Generic(x, int: 1, default: 0);
  // <- keyword
  //            ^ keyword
  if (y >= 1) goto done;
  //    ^ operator
  //          ^ keyword
  y <<= 2;
  // ^ operator
done:
  return !y;
  //     ^ operator
}
