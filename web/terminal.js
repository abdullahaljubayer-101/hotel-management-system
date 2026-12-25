import createApp from "./app.js";

const screen = document.querySelector(".screen");
const restartButton = document.querySelector("button");
const decoder = new TextDecoder();

function write(text, className) {
  const span = document.createElement("span");
  span.textContent = text;
  if (className) span.className = className;
  screen.append(span);
  screen.scrollTop = screen.scrollHeight;
}

// The C program prints one byte at a time, so collect them before showing.
let bytes = [];

function flush() {
  if (bytes.length === 0) return;
  write(decoder.decode(new Uint8Array(bytes)));
  bytes = [];
}

// The C program calls this when it waits for the user to type a line.
function readLine() {
  flush();

  return new Promise((resolve) => {
    const input = document.createElement("input");
    input.setAttribute("aria-label", "Type here and press Enter");
    input.autocapitalize = "off";
    input.autocomplete = "off";
    input.spellcheck = false;
    input.enterKeyHint = "send";
    screen.append(input);
    input.focus({ preventScroll: true });
    screen.scrollTop = screen.scrollHeight;

    input.addEventListener("keydown", (event) => {
      if (event.key !== "Enter" || event.isComposing) return;
      input.remove();
      write(input.value + "\n", "typed");
      resolve(input.value);
    });
  });
}

restartButton.addEventListener("click", () => location.reload());

screen.addEventListener("click", () => {
  // Do not steal the focus while the user is selecting text.
  if (getSelection().isCollapsed) screen.querySelector("input")?.focus();
});

createApp({
  readLine,
  stdout: (byte) => byte !== null && bytes.push(byte),
  onExit: () => {
    flush();
    write("\n[Program ended. Press Restart to run it again.]\n");
  },
}).catch((error) => {
  if (error?.name === "ExitStatus") return;
  write("\nThe demo could not start. Please reload the page.\n");
  console.error(error);
});
