# Corner Grocer | C++ purchase tracker

John O'Brien · CS 210 Programming Languages · Project Three

## What problem did I solve?

Corner Grocer wanted to know which produce items customers bought most often so the store could plan its displays. I built a C++ console program that turns a daily purchase log into searchable counts and a histogram. With the supplied data, the store can see at a glance that cranberries and zucchini each sold 10 times while onions sold four times.

## What did I do particularly well?

I kept the reports consistent. The program reads the purchase file once and stores each item and its count in a `std::map`. I wrote one function, `writeCounts`, that sends the same alphabetical list to either the screen or the backup file. That way, a change to the report format only needs to happen in one place.

## Where could I improve the code?

The program treats each word as a separate item, so it would count “green beans” as two products. I would switch to one purchase per line and update the search prompt to accept full names. I would also write the backup to a temporary file and replace the previous backup only after the new one finishes successfully. That would help preserve the last complete report if a write fails.

## What challenged me, and what helped?

One challenge was deciding what the program should do when a menu entry starts with a valid number but includes extra characters. For example, entering `2x` should give the user another chance to choose an option. I used `std::getline` to capture the entire response and a string stream to check for extra words. I then compared the complete entry with the allowed choices. For future projects, I plan to keep a small set of invalid inputs for testing and use cppreference to check how C++ streams handle input errors.

## What skills will I use again?

I learned how to turn a long list of records into a useful summary and check the results against the original data. For this project, the 20 item counts should add up to 104 purchases. I could use the same approach to check an inventory report or count recurring errors in a system log.

## How did I make the program easy to maintain?

I kept the menu and prompts in `main.cpp` and put the counting and reporting logic in the `GroceryTracker` class. The header lists the available operations, and names like `frequencyOf` and `printHistogram` explain what each function does. I also used the same `formatName` function for purchases and searches so capitalization rules stay consistent.

## Run the program

Open `CornerGrocer.sln` in Visual Studio with Desktop development with C++ installed. Select x64 and press Ctrl+F5. Alternatively, run these commands from the project directory on Linux with GCC installed.

```sh
g++ -std=c++17 main.cpp GroceryTracker.cpp -o grocer
./grocer
```

Keep `CS210_Project_Three_Input_File.txt` in the working directory. The program creates or replaces `frequency.dat` at startup.

| Choice | Action | Sample check |
| --- | --- | --- |
| 1 | Search for one item | APPLES returns 4 |
| 2 | List purchase counts | Apples 4 |
| 3 | Display the histogram | Apples has four stars |
| 4 | Exit | Goodbye! |

## Acknowledgment

I used OpenAI’s ChatGPT to help develop and test the project and draft the portfolio reflection.
