# A pre-allocated C++ header-only ring buffer for string messages

## Example

see [src/unicode_example.cpp](src/unicode_example.cpp) for an example of how to instantiate a ring buffer:
```cpp
#include <iostream>
#include <array>
#include "fixed_size_string_buffer.h"

/*
 * test out printing of queues with special characters
 */

constexpr size_t num = 25;
auto foo = FixedSizeStringBuffer<num>();

template <class T>
void print(T buf) {
  std::cout << buf;
}

int main() {

  // push strings into buffer
  print(foo);
  foo.push("1\t✊\n");  print(foo);
  foo.push("2 ✋\t^["); print(foo);
  foo.push("3 ✌️\r\n"); print(foo);
  // inspect them
  foo.dump_long_str(std::cout);
  std::cout << "foo.front(): " << foo.front()  << "\n";
  std::cout << "foo.back() : " << foo.back()   << "\n";
  std::cout << "foo[0]     : " << foo[0]       << "\n";
  std::cout << "foo.pop()  : " << foo.pop()    << "\n";
  std::cout << "foo[0]     : " << foo[0]       << "\n";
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
 buf[25] = ⎨ ┤1  ␉  ⍰  ⍰  ⍰  ␊├ •  •  •  •  •  •  •  •  •  •  •  •  •  •  •  •  •  •  • ⎬
           ⎩ ╰────────────────╯                                                         ⎭
           ⎧ ╭────────────────╮╭───────────────────╮                                    ⎫
 buf[25] = ⎨ ┤1  ␉  ⍰  ⍰  ⍰  ␊││2     ⍰  ⍰  ⍰  ␉   ├ •  •  •  •  •  •  •  •  •  •  •  • ⎬
           ⎩ ╰────────────────╯╰───────────────────╯                                    ⎭
           ⎧ ╭────────────────╮╭───────────────────╮╭────────────────────────────╮      ⎫
 buf[25] = ⎨ ┤1  ␉  ⍰  ⍰  ⍰  ␊││2     ⍰  ⍰  ⍰  ␉  ␛││3     ⍰  ⍰  ⍰  ⍰  ⍰  ⍰  ␍  ␊├ •  • ⎬
           ⎩ ╰────────────────╯╰───────────────────╯╰────────────────────────────╯      ⎭
```