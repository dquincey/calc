# Calc

This is meant to be a calculator inspired by Emacs' **calc**. 
I like the concept of the declare first, do later mindset, where you note down all the values you would need for a certain problem, and then 
rearrange it in order to do things in the right order.
Emacs' calc doesn't *really* emulate this. So I'm gonna try do it myself using **termbox2** and c++.

 I was initially planning to try to do this in *rust* with *ratatui*. But 
that didn't seem to be as intuitive as I'd hoped (Changed my mind more that half way through). So I'm sticking to c++. I tried things _FTXUI_ but now I've decided on the
more barebones *termbox2* and it's been going quite well. That's why the first release has pretty much nothing - I changed my mind too much.

<img width="830" height="674" alt="image" src="https://github.com/user-attachments/assets/226b9652-262a-48ac-b717-639031e8296d" />

## List of features
_Please note that this is only for the latest release. Earlier ones will have less of these_
 - Negative numbers
 - Moving parts on the stack
 - Deletion in the stack
 - selection
 - Operations on selected text
 - Classic +-*/ 
 - Expression evaluation in the text box
 - Automatically puts commas into your numbers for readability 
 - Exponent and square root operations
 - Undoing

### What it can't do 
 - Copying of text
 - Pi operations
 - Fraction

## Usage 
 - When you type in a number (or expression e.g 11+4) into the stack and press **Enter** it will be pushed to the stack (text box at the top). (You can even do something like **5+** **Enter** and it will add 5 to the current thing on the stack)
 - From here you have access to some functions including selection, moving, operations (add, multiply, etc) , deletion
 - For editing, you can press *e* or *E*. *e* will paste the number under the cursor in to the editing box, while *E* won't 
 - When selecting, you can also do these same actions but to the whole selection  
 
| Function | Keybind| Symbol for expressions (if any) |
| -------- | ------- | ---|
| move focus up/down| *j/k*| |
| toggle selection mode  | *v (or shift-v)*| |
| move line(s)    | *shift j/k*| |
| edit line(s)    | *e*| |
| edit line(s) without using the current one  | *E*| |
| add     | *a*|*+* |
| subtract| *s*|*-* |
| divide| *d*|*/* |
| multiply    | *m*|_*_ |
| exponent (power)| *p*|_^_ |
| root | *r*|_R_ |
| delete line | *shift d*| | 
| delete line and move back | *backspace*| |
| clear stack| *c*| |
| clear text| *escape*| |
| undo| *u*| |
| redo| *shift u*| |
| exit | *q*| |


- When you are selecting text, you might wonder which way the non commutative operations go (division, subtraction), well, it's the way that the *focus* is relative to the *selection origin*.
If you had two numbers in the stack, 8 and 4:

| Stack | 
| --- |
|   8|       
| > 4|

and you started at `4`, pressed *v* and then pressed *k* to select 8 as well. It would do 8 / 4.

| Stack | 
| --- |
|> **8**|       
| **4**|       

(*press d*)

| Stack | 
| --- |
|> 2|       

if you went the other way it would do 4/8.

And when you aren't selecting it will do the operation with the number above the focus. So with the previous example, just pressing *d* would yield the same result.

## If you wanna try it 

_This will only work with linux_

Go to the releases and ideally click the top one.

### Installation process

-    Press on the **calc** file located at the bottom of a release page. It should go to your `~/Downloads` folder.
-    Open the terminal
-    Then you can run `cd ~/Downloads/` To get into the downloads
-    Run `chmod +x calc`

You can now run it with `./calc`

Press **q**  to exit.
