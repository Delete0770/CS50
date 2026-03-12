def get_int(s):
    while True:
        print(s, end="")
        x = input()
        try:
            return int(x)
        except ValueError:
            pass

# prompt for input
card = get_int("Number: ")

# calculate checksum
checksum = 0
counter = 0

"""
Multiply every other digit by 2, starting with the number’s second-to-last digit,
and then add those products’ digits together.
"""

for l in reversed(str(card)):
    if counter % 2 != 0:
        n = int(l) * 2
        if n > 9:
            m = 0
            for i in str(n):
                m += int(i)
        else:
            m = n
        checksum += m
    counter += 1

counter = 0

# Add the sum to the sum of the digits that weren’t multiplied by 2.
for l in reversed(str(card)):
    if counter % 2 == 0:
        checksum += int(l)
    counter += 1

# If the total’s last digit is 0 (or, put more formally, if the total modulo 10 is congruent to 0),
# the number is valid!
if checksum % 10 != 0:
    print("INVALID")
else:
    if len(str(card)) <= 13:
        print("INVALID")
    elif str(card)[0] == "3" and (str(card)[1] == "4" or str(card)[1] == "7") and len(str(card)) == 15:
        print("AMEX")
    elif str(card)[0] == "4" and (len(str(card)) == 13 or len(str(card)) == 16):
        print("VISA")
    elif int(str(card)[1]) >= 1 and int(str(card)[1]) <= 5 and len(str(card)) == 16:
        print("MASTERCARD")
    else:
        print("INVALID")

