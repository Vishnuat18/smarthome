const express = require('express');
const app = express();
const port = 3000;

app.use(express.static('public'));

// Home page
app.get('/', (req, res) => {
  res.sendFile(__dirname + '/public/index.html');
});

// API Routes
app.get('/lighton', (req, res) => {
  console.log("LIGHT ON");
  res.send("Light ON");
});

app.get('/lightoff', (req, res) => {
  console.log("LIGHT OFF");
  res.send("Light OFF");
});

app.get('/fanon', (req, res) => {
  console.log("FAN ON");
  res.send("Fan ON");
});

app.get('/fanoff', (req, res) => {
  console.log("FAN OFF");
  res.send("Fan OFF");
});

app.listen(port, () => {
  console.log(`Server running at http://localhost:${port}`);
});