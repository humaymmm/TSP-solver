var Module = {
  onRuntimeInitialized() {
    const t0 = performance.now();
    Module._solve();
    const ms = (performance.now() - t0).toFixed(1);

    const total = Module._get_total();
    const ptsPtr = Module._get_pts() >> 2;
    const usedPtr = Module._get_used() >> 2;

    const ctx = document.getElementById("c").getContext("2d");
    const scale = 5.8;

    ctx.strokeStyle = "#00ffcc";
    ctx.lineWidth = 1.2;
    ctx.beginPath();
    for (let i = 0; i < 500; i++) {
      const city = Module.HEAP32[usedPtr + i];
      const x = Module.HEAP32[ptsPtr + city * 2] * scale + 10;
      const y = Module.HEAP32[ptsPtr + city * 2 + 1] * scale + 10;
      i === 0 ? ctx.moveTo(x, y) : ctx.lineTo(x, y);
    }
    ctx.stroke();

    ctx.fillStyle = "#ff4444";
    for (let i = 0; i < 500; i++) {
      const x = Module.HEAP32[ptsPtr + i * 2] * scale + 8;
      const y = Module.HEAP32[ptsPtr + i * 2 + 1] * scale + 8;
      ctx.fillRect(x, y, 4, 4);
    }

    ctx.fillStyle = "#ffffff";
    ctx.font = "16px monospace";
    ctx.fillText(`Distance: ${total.toFixed(2)} | C++ Wasm: ${ms} ms`, 15, 25);
  }
};
