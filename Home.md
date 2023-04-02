# A pre-allocated C++ header-only ring buffer for string messages

## Example

see [src/unicode_example.cpp](src/unicode_example.cpp) for an example of how to instantiate a ring buffer:
```cpp
#include <iostream>
#include "fixed_size_string_buffer.h"

/*
 * test out printing of queues with special characters
 */


int main() {

  constexpr size_t num = 25;
  auto foo = FixedSizeStringBuffer<num>();

  // push strings into buffer
  std::cout << foo;
  foo.push("1\t✊\n");  std::cout << foo;
  foo.push("2✋\t\v");  std::cout << foo;
  foo.push("3 ✌️i\r\n"); std::cout << foo;
  foo.push("1\t✊\n");  std::cout << foo;

  return 0;
}
```
this example can be compiled and run with:
```bash
g++ -std=c++17 -I include src/unicode_example.cpp
./a.out
```
which will produce:
```bash
           ⎧                                                                            ⎫
 buf[25] = ⎨  •  •  •  •  •  •  •  •  •  •  •  •  •  •  •  •  •  •  •  •  •  •  •  •  • ⎬
           ⎩                                                                            ⎭
           ⎧ ╭────────────────╮                                                         ⎫
 buf[25] = ⎨ ┤1  ␉  �  �  �  ␊├ •  •  •  •  •  •  •  •  •  •  •  •  •  •  •  •  •  •  • ⎬
           ⎩ ╰────────────────╯                                                         ⎭
           ⎧ ╭────────────────╮╭────────────────╮                                       ⎫
 buf[25] = ⎨ ┤1  ␉  �  �  �  ␊││2  �  �  �  ␉  ␋├ •  •  •  •  •  •  •  •  •  •  •  •  • ⎬
           ⎩ ╰────────────────╯╰────────────────╯                                       ⎭
           ⎧ ╭────────────────╮╭────────────────╮╭────────────────────────────╮         ⎫
 buf[25] = ⎨ ┤1  ␉  �  �  �  ␊││2  �  �  �  ␉  ␋││3  ␠  �  �  �  �  �  �  ␍  ␊├ •  •  • ⎬
           ⎩ ╰────────────────╯╰────────────────╯╰────────────────────────────╯         ⎭
           ⎧ ────────╮         ╭────────────────╮╭────────────────────────────╮╭────────⎫
 buf[25] = ⎨  �  �  ␊├ �  �  ␊ ┤2  �  �  �  ␉  ␋││3  ␠  �  �  �  �  �  �  ␍  ␊││1  ␉  � ⎬
           ⎩ ────────╯         ╰────────────────╯╰────────────────────────────╯╰────────⎭
```

When multi-char unicode characters are broken into char pieces, they don't have a valid printable value.


