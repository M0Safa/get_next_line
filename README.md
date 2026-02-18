# 📄 get_next_line — 42 Beirut

---

## 📖 Project Overview

The **get_next_line** project is a fundamental milestone in the 42 curriculum. The objective is to write a function that returns a line read from a file descriptor (`fd`). 

While it sounds simple, the project introduces the complex challenge of **reading a file without knowing its size beforehand** and handling memory across multiple function calls. It is the first time a 42 student encounters **static variables**, which are essential for maintaining state in C.

> "A line is a succession of characters that end with '\n' (ascii code 0x0a) or with the End Of File (EOF)."

---

## 🛠️ Technical Implementation

### The Core Logic
The function operates by reading from a file descriptor into a buffer of a size defined at compilation (`BUFFER_SIZE`). 

1. **Read & Accumulate:** It reads from the `fd` and appends the content to a "stash" (a static string).
2. **Search:** It checks if a newline character (`\n`) exists in the stash.
3. **Extract:** If found, it "extracts" the line to return it to the user.
4. **Save Leftovers:** Any characters read *after* the newline are kept in the static variable to be used in the next call.
5. **Clean up:** If there is nothing more to read or an error occurs, it carefully frees all allocated memory.



### Memory Management & Static Variables
In C, local variables are lost when a function finishes. To solve this, we use a **Static Variable**. This variable stays in the **Data Segment** of the memory, allowing it to "remember" what was left in the buffer from the previous call.



---

## 📂 Project Structure

| File | Purpose |
| :--- | :--- |
| `get_next_line.c` | Main logic: reading from FD and managing the static "stash". |
| `get_next_line_utils.c` | Custom implementations of `strjoin`, `strlen`, `strchr`, and `substr`. |
| `get_next_line.h` | Header file containing prototypes and the `BUFFER_SIZE` macro. |

### 🌟 Bonus Version
My implementation includes the bonus requirements:
* **Multiple File Descriptors:** It can manage multiple file descriptors simultaneously. You can read one line from `fd 3`, one from `fd 4`, and another from `fd 5` without losing the progress of any of them.
* **Single Static Variable:** Achieved the logic using only one static variable for maximum efficiency.

---

## 🚀 Usage & Compilation

To use this function in your project, follow these steps:

1. **Include the header** in your code:
   ```c
   #include "get_next_line.h"
