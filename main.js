// Paste the output of ./tsp below:
const pts = [[10,20],[80,30],[90,85],[20,75]];
const used = [0,1,2,3];

const ctx = document.getElementById("c").getContext("2d");
const scale = 5.8; // Scales 1..100 coordinates to fit 600x600 canvas

// Draw the open TSP path (matches your 0..498 loop)
ctx.strokeStyle = "#00ffcc";
ctx.lineWidth = 1.2;
ctx.beginPath();
used.forEach((idx, i) => {
  const x = pts[idx][0] * scale + 10;
  const y = pts[idx][1] * scale + 10;
  i === 0 ? ctx.moveTo(x, y) : ctx.lineTo(x, y);
});
ctx.stroke();

// Draw the 500 city dots
ctx.fillStyle = "#ff4444";
pts.forEach(p => ctx.fillRect(p[0] * scale + 8, p[1] * scale + 8, 4, 4));
