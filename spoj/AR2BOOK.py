import sys
lines = [l.rstrip('\r') for l in sys.stdin.read().splitlines()]
lines = [l.strip() for l in lines if l.strip() != '']
title, author, subject, bid = lines[0], lines[1], lines[2], lines[3]
sys.stdout.write(title + " : " + author + " : " + subject + " : " + bid + "\n")
