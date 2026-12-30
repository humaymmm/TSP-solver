// 1. PASTE YOUR TWO C++ ARRAYS HERE:
const pts = [[...],[...]];
const used = [0, ...];

// 2. COMPUTE EXACT TOTAL DISTANCE AUTOMATICALLY:
let total = 0;
for (let i = 0; i < used.length - 1; i++) {
  const [x1, y1] = pts[used[i]];
  const [x2, y2] = pts[used[i + 1]];
  total += Math.hypot(x2 - x1, y2 - y1);
}

// 3. DRAW PATH, CITIES, AND TOTAL DISTANCE:
const ctx = document.getElementById("c").getContext("2d");
const scale = 5.8;

ctx.strokeStyle = "#00ffcc";
ctx.lineWidth = 1.2;
ctx.beginPath();
used.forEach((idx, i) => {
  const x = pts[idx][0] * scale + 10;
  const y = pts[idx][1] * scale + 10;
  i === 0 ? ctx.moveTo(x, y) : ctx.lineTo(x, y);
});
ctx.stroke();

ctx.fillStyle = "#ff4444";
pts.forEach(p => ctx.fillRect(p[0] * scale + 8, p[1] * scale + 8, 4, 4));

ctx.fillStyle = "#ffffff";
ctx.font = "16px monospace";
ctx.fillText(`Total Distance: ${total.toFixed(2)}`, 15, 25);
