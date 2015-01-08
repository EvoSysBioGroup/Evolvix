process.stdin.on('data', (str) => {
  process.send('NO');
});
