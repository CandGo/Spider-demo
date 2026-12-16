# Spider-demo

## 如何编译运行（离线示例）

这是 C++ 项目。使用 GCC 工具链时，请用 **`g++`** 编译和链接 C++ 程序。下面的 `offline.cpp` 只依赖 C++ 标准库，读取本地示例页面，统计不重复的链接数量，不访问链接、不采集邮箱，也不写出数据文件。

在仓库根目录运行以下命令。Windows 需要带 `g++` 的 MinGW-w64；Linux 可使用 GCC，macOS 可用 `clang++` 替换 `g++`。

**Windows（PowerShell）：**

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic offline.cpp -o spider-offline.exe
.\spider-offline.exe sample.html
```

**Linux / macOS：**

```sh
g++ -std=c++17 -Wall -Wextra -pedantic offline.cpp -o spider-offline
./spider-offline sample.html
```

预期输出：

```text
Unique links: 2
```

示例中 `intro.html` 出现两次，只计一次。示例仅演示同一行内带引号的 `href` 属性和字符串去重，不是通用 HTML 解析器。未提供文件名时程序返回 `2`，文件无法打开时返回 `1`。

## 为什么直接编译旧文件会报错？

`Spider.cpp` 是早期 Windows 代码，依赖 Winsock 和非标准的 `hash_set`，还使用了不符合标准的 `void main`。这些问题不只是 `gcc` 和 `g++` 的区别。上面的离线示例使用 `std::unordered_set` 和 `int main`，可以独立编译；它不构建或运行历史版 `Spider.cpp`。
