# Writer and Reader Program

This program demonstrates **semaphores** and **shared memory** for an Operating Systems assignment.

## How It Works

**Writer Process:**
- Takes user input and writes to shared memory
- Prints: `"Writer wrote: {user_message}"`
- Notifies reader via semaphore

**Reader Process:** 
- Waits for semaphore signal from writer
- Reads message from shared memory
- Prints: `"Reader read: {user_input}"`
- Signals writer that memory slot is available

## Running the Program

### 1. Compile Both Programs
```bash
g++ writer.cpp -o write -lrt -lpthread
g++ reader.cpp -o read -lrt -lpthread
```

### 2. Open Two Terminal Windows

### 3. Start the Programs
**Terminal 1:** Start the writer
```bash
./write
```

**Terminal 2:** Start the reader  
```bash
./read
```

### 4. Test the Communication
Type messages in the writer terminal and watch them appear instantly in the reader terminal.

Type `quit` to exit both programs.

## Key Concepts

### Semaphores
Provide synchronization between processes by locking critical sections, ensuring only one process has access at a time.

### Mutual Exclusion  
When a process is executing in its critical section, no other processes can execute in their critical sections.

### Shared Memory
A manually-set memory address that multiple processes can access for inter-process communication.

## Example Output

**Writer Terminal:**
```
./write 
hey
Writer wrote: hey
whats up
Writer wrote: whats up
how are you?
Writer wrote: how are you?
what is your fav color?
Writer wrote: what is your fav color?
w
Writer wrote: w
w's in the chattt
Writer wrote: w's in the chattt
```

**Reader Terminal:**
```
./read 
Reader read: hey
Reader read: whats up
Reader read: how are you?
Reader read: what is your fav color?
Reader read: w
Reader read: w's in the chattt
```
