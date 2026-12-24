#define WIDTH 4
//      ^ definition.macro
#define TWICE(x) ((x) * 2)
//      ^ definition.macro

struct box { int w; };
//     ^ definition.class
union cell { int i; };
//    ^ definition.class
enum side { LEFT };
//   ^ definition.enum
//          ^ definition.constant

typedef struct box box_t;
//                 ^ definition.type
typedef struct box *box_ptr;
//                  ^ definition.type
typedef int (*visit_fn)(int);
//            ^ definition.type

extern int shared;
const int limit = 3;
//        ^ definition.constant
int total = 0;
//  ^ definition.variable
int grid[4];
//  ^ definition.variable

int area(int w);
int area(int w) { return TWICE(w); }
//  ^ definition.function
//                       ^ reference.call
char *label(void) { return 0; }
//    ^ definition.function
char **split(void) { return 0; }
//     ^ definition.function
