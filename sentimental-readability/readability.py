#from CS50 import get_string

alphabet = ['a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm', 'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v', 'w', 'x', 'y', 'z']
text = input("Text: ")

letters = 0
words = 1
sentences = 0

for l in text:
    if l == " ":
        words += 1
    elif l == "." or l == "!" or l == "?":
        sentences += 1
    elif l.lower() in alphabet:
        letters += 1


L = letters / words * 100
S = sentences / words * 100

grade = (0.0588 * L) - (0.296 * S) - 15.8

if grade <= 1.5:
    print("Before Grade 1")
elif grade >= 16:
    print("Grade: 16+")
else:
    print(f"Grade: {round(grade)}")