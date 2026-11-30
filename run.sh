# Note the use of |
# The output from producer (tgmr) is "piped" to the consumer (rtdp.exe)
# The producer was written in TypeScript and compiled to JavaScript
# You need Node.js (https://nodejs.org/) to run JavaScript code
node tgmr | ./rtdp.exe
