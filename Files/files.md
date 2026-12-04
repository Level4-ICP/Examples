# Files

There are two types of files, `text files` and `binary files`.

`text files` are written in the ASCII code and are readable by other programs, such as text editors. Text files are
portable and common file formats such as HTML, XML, Markdown and JSON are examples of text files.

`binary files` on the other hand are raw binary data and as a rule are not readable by other programs, as they would
have to know the exact format.

You would have to know that a file is structured as two integers, a float and a 25 character string for
example. Note that it's not even that simple as some processors are `big endian` and some are `little endian`, that
means they store the four bytes that make up an integer in a different order from each other!

The upshot is that binary files are just about encrypted.

Examples of binary files are Excel and Word xlsx and docx files. Essentially you need the program that wrote it to read it!

We use both types for different reasons. If we are writing and reading data for only our program and/or we want fast random access to the file then we'd use a binary
file,
but if we want it to be readable by other programs, or usable in the future, then we'd use text files.

An example of using text files is anything that communicates over the internet, because that is communication between
different types of application,
that is why it uses HTML, XML and JSON.

The text files takes up more space because each digit in a number types up one byte, so `10` would take up two bytes but `1000000` would take up seven bytes. 
In a binary file, both would take up four bytes.

## Text Files

These are the simplest because we can create a file in a text editor and read it with our program and write a file and
then see it in a text editor.

### stages

It involves

* Opening a file (it may not open, if it can't be found)
* Read/Write from/to the file
* Close the file (once opened it is locked, so other programs can't access it, so we must free it up)

### Opening a file

```c
FILE *file = fopen("example.txt", "r");

```

Here we define a FILE pointer and call the `fopen` function (from the `stdio.h` library).

We are trying to open `"example.txt"` and the `"r"` means read mode.

If the file fails to open, it can't be found probably, `fopen` will return `NULL`. So the first thing we should do is
check that it has opened.

```c
if (file == NULL)
{
    printf("Could not open example.txt\n");
    return 1; // return to caller, i.e. don't continue to code that reads the file.
}

```

If the file did open then the file pointer will hold the address in memory of where information about the file is stored
that other file functions need to deal with the file.
The important thing is that it isn't `NULL`. If it isn't, that's all we need to know that everything is, so far, ok, and
all we have to do is pass this `file` pointer to the other file functions.

### Reading from the file

To read a line of text from the file, we need somewhere to store it, a `char` array (a buffer). Let's make it 256
characters long so it can hold a typical line plus its ending characters:

```c
char line[256];

```

We can read a line at a time using `fgets()`:

```c
fgets(line, sizeof(line), file);

```

There are three arguments here:

* `line`: the `char` array where the text is stored.
* `sizeof(line)`: the maximum number of bytes to read, which stops `fgets()` from overflowing the array if a line in the
  file is too long.
* `file`: the `FILE *` pointer we got from `fopen()`.

`fgets()` returns `line` when it reads a line successfully, and returns `NULL` when it reaches the end of the file (or
hits an error). What we do with it is we pass the data structure we want it to read into, here `line` would be declared
as an array of characters (a string). If it succeeds it will fill this with characters from the file and return a pointer
to the passed in `line`, if it fails the pointer will be NULL. If it didn't return something we wouldn't know whether it worked.
It just seems a bit pointless returning a pointer to a data structure we've already given it and it is, unless it returns NULL.

Using a `do ... while` loop, we read a line into `line`, check if it succeeded (`!= NULL`), print it, and keep going
until `fgets()` returns `NULL`:

```c
do
  {
    result = fgets(line, sizeof(line), file);
    if (result != NULL)
    {
      printf("%s", line);
    }
  } while (result != NULL);

```

A couple of important details here:

* **Why check `!= NULL` inside the loop?** On the final pass, `fgets()` hits the end of the file and returns `NULL`.
  Checking `!= NULL` stops us from printing a leftover/stale line a second time.
* **Why no `\n` in `printf("%s", line)`?** `fgets()` usually keeps the newline character (`\n`) from the end of the line
  in the file, so `printf("%s", line)` already moves onto the next line.

### Closing the file

Once we have finished reading from the file, we must close it using `fclose()`:

```c
fclose(file);

```

Closing releases the operating system's lock and resources associated with the file. It's good practice to always pair a
successful `fopen()` with `fclose()`.

### Complete Example

Putting all three stages together into a complete program:

```c
#include <stdio.h>

int main(void)
{
    FILE *file = fopen("example.txt", "r");
    if (file == NULL)
    {
        printf("Could not open example.txt\n");
        return 1;
    }

    char line[256];

    do
    {
        result = fgets(line, sizeof(line), file);
        if (result != NULL)
        {
            printf("%s", line);
        }
  } while (result != NULL);

    fclose(file);
    return 0;
}

```
Note, it is more common to use in-line calls to the functions inside the ifs and whiles.

For example
```c++
while (fgets(line, sizeof(line), file) != NULL)
{
    printf("%s", line);
}
```
NULL is evaluated as false, so if the fgets() returns NULL then it triggers the exit of the loop.
It just isn't as clear to explain. Either way is fine, but you can see this way has reduced the complexity of the code by removing the if.

### Trying It Out

1. Create a plain text file called `example.txt` in the same folder your program runs from, and add a few lines of text.
2. Compile and run the program.
3. Try renaming `example.txt` temporarily to test your `file == NULL` error message.

### Writing to a File

Writing to a text file follows the exact same three stages—open, write, close—except we pass `"w"` (write mode) to
`fopen()`:

```c
FILE *file = fopen("output.txt", "w");
if (file == NULL)
{
    printf("Could not open output.txt for writing\n");
    return 1;
}

```

A crucial warning with `"w"` mode: **if `output.txt` already exists, `"w"` wipes out its existing contents immediately**
and starts with an empty file. If the file doesn't exist yet, `"w"` creates it for you. See the table at the end for other options, i.e. appending to a file.

To write text into the file, we use `fprintf()`—which works just like `printf()`, except its first argument is the
`FILE *` pointer:

```c
fprintf(file, "First line of text\n");
fprintf(file, "Score: %d\n", 42);

```

Notice that just like `printf()`, `fprintf()` does not automatically add a newline at the end, so we include `\n` when
we want a new line.

Once finished, we close the file with `fclose(file)` so everything is flushed and saved properly.

### Appending to a File

Sometimes you don't want to erase what is already in a file—you want to add new lines onto the end of it. For that, use
`"a"` (append mode):

```c
FILE *file = fopen("output.txt", "a");
if (file == NULL)
{
    printf("Could not open output.txt for appending\n");
    return 1;
}

fprintf(file, "Appended line\n");
fclose(file);

```

How `"a"` behaves:

* If `output.txt` already exists, existing text is kept and new output is written at the end of the file.
* If `output.txt` does not exist yet, `"a"` creates it and writes from the start.

### Complete Example (Write and Append)

```c
#include <stdio.h>

int main(void)
{
    // 1. Create or overwrite output.txt
    FILE *file = fopen("output.txt", "w");
    if (file == NULL)
    {
        printf("Could not open output.txt for writing\n");
        return 1;
    }

    fprintf(file, "Line 1: Starting fresh\n");
    fprintf(file, "Line 2: Second line\n");
    fclose(file);

    // 2. Append to the end of output.txt without losing earlier lines
    file = fopen("output.txt", "a");
    if (file == NULL)
    {
        printf("Could not open output.txt for appending\n");
        return 1;
    }

    fprintf(file, "Line 3: Added later\n");
    fclose(file);

    return 0;
}

```
Try changing the first fopen to be a "a" instead of a "w" and you will see the file has the three lines twice.

### Summary of Common Text File Modes

* `"r"`: Read an existing file (returns `NULL` if it does not exist).
* `"w"`: Write a new file, or **overwrite** an existing file from scratch.
* `"a"`: **Append** to the end of an existing file, or create a new file if it does not exist.

### Trying It Out

1. Run the program above and open `output.txt` in a text editor to check all three lines are there.
2. Run it a second time—notice `output.txt` still has three lines rather than six, because the `"w"` step resets the
   file before the `"a"` step adds `Line 3`.
3. Change the first `fopen()` mode from `"w"` to `"a"` and run it again to see how lines build up when `"w"` isn't
   wiping it first.

## Binary Files

As covered in the opening section on files, binary files store raw bytes in memory rather than ASCII text. The overall
pattern is still the same three stages— **open**, **read/write**, and **close**—with the same `NULL` check after
`fopen()` and the same `fclose()` call at the end.

The main differences when working with binary files in C are:

* **Binary file modes:** Add `"b"` to the mode string (`"wb"` for writing, `"rb"` for reading, and `"ab"` for
  appending). This tells the C runtime not to translate line endings such as `\r\n` into `\n`.
* **`fwrite()` and `fread()` instead of `fprintf()` and `fgets()`:** Instead of formatting or scanning text lines, you
  copy blocks of raw bytes directly between memory and the file.
* Binary files allow `random acccess`. This means you can go straight to an element in a file without having to read through it first. You would have to know how big each record is in bytes and each record must be of the same length. The file pointer can then be moved by that amount. `fseek()` allows the file pointer to be moved. Random access is not covered here.

### Writing to a Binary File (`"wb"` and `fwrite()`)
Note, here I'm covering writing before reading, because we need to write something before we can see an example of reading!
With text files I could just create one with a text editor.

`fwrite()` copies raw bytes straight from a variable or array in memory into the file:

```c
fwrite(&address_of_data, size_of_each_item, number_of_items, file);

```

Its four arguments are:

* `&address_of_data`: the memory address of what you want to write (for a single variable or struct, use `&`; for an
  array name, the array already decays to its starting address).
* `size_of_each_item`: almost always `sizeof(...)` so your code isn't hardcoded to byte sizes like `4` or `16`.
* `number_of_items`: how many items of that size to write (e.g. `1` for a single variable, or `count` for an array).
* `file`: the `FILE *` pointer returned by `fopen()`.

`fwrite()` returns the **number of items successfully written** (not the number of bytes). Checking that it matches the
number of items you requested is a good habit.

Here is an example writing an integer, a `double`, and a `struct` to `data.bin`:

```c
#include <stdio.h>

typedef struct
{
    int id;
    float score;
} Record;

int main(void)
{
    FILE *file = fopen("data.bin", "wb");
    if (file == NULL)
    {
        printf("Could not open data.bin for writing\n");
        return 1;
    }

    int count = 5;
    double average = 73.5;
    Record item = {101, 88.25f};

    fwrite(&count, sizeof(int), 1, file);
    fwrite(&average, sizeof(double), 1, file);
    fwrite(&item, sizeof(Record), 1, file);

    fclose(file);
    return 0;
}

```

### Reading from a Binary File (`"rb"` and `fread()`)

`fread()` reads raw bytes back from the file into memory using the exact same four arguments:

```c
fread(&address_of_destination, size_of_each_item, number_of_items, file);

```

Like `fwrite()`, `fread()` returns the **number of items actually read**. When it reaches the end of the file, it
returns fewer items than requested (or `0`).

Crucially, **you must read the data back in the exact same order and types that you wrote it**. The file itself doesn't
label whether bytes are an `int`, a `float`, or a `struct`—your program's `fread()` calls define the layout.

```c
#include <stdio.h>

typedef struct
{
    int id;
    float score;
} Record;

int main(void)
{
    FILE *file = fopen("data.bin", "rb");
    if (file == NULL)
    {
        printf("Could not open data.bin for reading\n");
        return 1;
    }

    int count = 0;
    double average = 0.0;
    Record item = {0};

    if (fread(&count, sizeof(int), 1, file) == 1 &&
        fread(&average, sizeof(double), 1, file) == 1 &&
        fread(&item, sizeof(Record), 1, file) == 1)
    {
        printf("Count: %d\n", count);
        printf("Average: %.2f\n", average);
        printf("Record: id=%d, score=%.2f\n", item.id, item.score);
    }

    fclose(file);
    return 0;
}

```

### Appending to a Binary File (`"ab"`)

Just as `"a"` appends to a text file, `"ab"` opens an existing binary file and positions writes at the end (or creates
the file if it doesn't exist yet):

```c
FILE *file = fopen("data.bin", "ab");
if (file == NULL)
{
    printf("Could not open data.bin for appending\n");
    return 1;
}

Record extra = {102, 91.0f};
fwrite(&extra, sizeof(Record), 1, file);
fclose(file);

```

### Key Pitfalls to Watch Out For

* **Pointers inside structs:** `fwrite(&my_struct, sizeof(my_struct), 1, file)` writes the bytes stored inside the
  struct itself. If a struct contains a `char *` pointer rather than a fixed `char name[32]` array, writing the struct
  writes the **memory address**—which will be meaningless when read back later or on another run.
* **Portability:** Because binary files mirror in-memory representations, differences in byte order (endianness), type
  sizes, or struct padding can make a binary file unreadable on a different machine or compiler setup. For data that
  needs to be inspected by hand or shared across different programs/systems, text formats are usually safer.
* **Don't open `data.bin` in a text editor expecting readable text:** Numbers like `73.5` are stored as IEEE-754
  floating-point bytes rather than ASCII digits `'7'`, `'3'`, `'.'`, `'5'`, so opening the file in a text editor will
  look like gibberish.

### Trying It Out

1. Compile and run the binary writer program to create `data.bin`.
2. Compile and run the binary reader program to confirm it reconstructs `count`, `average`, and `item`.
3. Try opening `data.bin` in a text editor or `cat`—you'll see raw non-text bytes rather than human-readable numbers.

## The feof() function
`foeof()` stands for file-end-of-file. It returns `true` if the end of file has been reached.
I haven't used it in the above examples as it can cause confusion and I only discuss it here for completeness.

`feof(FILE *stream)` is a standard C library function from `<stdio.h>` that tests the **end-of-file indicator** on a
stream (`FILE *`). It returns a non-zero value if the end-of-file indicator has been set for that stream, and `0`
otherwise.

### The Crucial Catch: `feof()` Does *Not* Predict the Next Read

A common source of confusion—especially for beginners—is assuming `feof(file)` becomes true as soon as the file pointer
reaches the very last byte of the file. It does not.

* The end-of-file indicator is only set **after** a read function (`fgets()`, `fread()`, `fgetc()`, `fscanf()`, etc.)
  **attempts** to read past the end of the file and fails to find data.
* Consequently, writing `while (!feof(file)) { fgets(...); process(...); }` almost always executes **one extra time**
  after the last valid record, causing you to process a failed read or print the previous line again.

### When and Why to Actually Use `feof()`

Rather than controlling a read loop, `feof()` is best used **after** a read function returns `NULL` or fewer items than
expected, to **distinguish between reaching the end of the file and hitting a genuine read error**:

```c
char line[256];
char *result = fgets(line, sizeof(line), file);

while (result != NULL)
{
    printf("%s", line);
    result = fgets(line, sizeof(line), file);
}

if (feof(file))
{
    printf("Reached end of file cleanly.\n");
}
else if (ferror(file))
{
    printf("An error occurred while reading the file.\n");
}

```

### Summary 

* **For driving loops:** Check the return value of the read function itself (`result != NULL` for `fgets()`, or
  `fread(...) == expected_count` for binary reads)—it directly tells you whether data was actually read.
* **For post-loop diagnostics:** Use `feof(file)` alongside `ferror(file)` after the loop finishes to explain *why* the
  read stopped (normal end of file versus an I/O error).

## Summary Table of File Opening

| Mode | Description |
| :--- | :--- |
| `"r"` | Opens a file for reading (the file must exist) |
| `"w"` | Opens a file for writing (created if it does not exist, overwritten if it does) |
| `"a"` | Opens a file for appending to the end (created if it does not exist) |
| `"r+"` | Opens a file for reading or writing (the file must exist) |
| `"w+"` | Opens for reading or writing (created if it does not exist, overwritten if it does) |
| `"a+"` | Opens a file for reading and appending (created if it does not exist) |

- Appending `"b"` indicates access to a binary file, rather than a text file, e.g. `"rb"`