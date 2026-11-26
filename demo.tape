# Records demo.gif with vhs: https://github.com/charmbracelet/vhs
# Run: vhs demo.tape

Output demo.gif

Set FontSize 14
Set Width 1300
Set Height 800
Set TypingSpeed 60ms

Hide
Type "python3 scripts/generate_logs.py --lines 100000 --seed 1 > access.log && clear"
Enter
Show

Type "./build/loglens access.log --status 500 --top 5"
Enter
Sleep 3s

Type "./build/loglens access.log --ui"
Enter
Sleep 3s

Type "/"
Type "login"
Sleep 2s
Enter
Down 5
Sleep 1s
PageDown
Sleep 2s

Type "q"
Sleep 1s
