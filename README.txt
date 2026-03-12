Name : Burra Saharsh
Roll Number : 23110071
Email : burra.saharsh@iitgn.ac.in
Programming Language Used (Part 3): C
Compilation Instructions:
Step 1 : gcc tokenizer.c -o tokenizer
Step 2 : .\tokenizer < test_casei.txt > temp_output.txt
Step 3 : diff test_casei_output.txt temp_output.txt

By running the above three commands we can spot any difference in the outputs.

Implementation Notes on Design Choice :

1. Only single-character operators are considered i.e.  +, -, *, /, = and hence multicharacters
like >= are split since = is a delimiter.

2. Characters not matching any category are taken as delimiters and are each marked as UNKNOWN. 
Example x>10 , if > is not a delimiter than x and 10 which are valid would be made into a unknown
single token.

3. Spaces, tabs, newlines, and carriage returns are treated as token separators and discarded. 

4. Empty lines or whitespace-only input produces no tokens 

Limitations:

1. The buffer size of the line and token are 1,000,000 characters.
