// Page logic for the neon_vm demo. Assembles text into bytes through the C
// bindings, then steps the WebAssembly VM and draws its state.
const OPS = { CONSTANT: 0, ADD: 1, SUBTRACT: 2, MULTIPLY: 3, DIVIDE: 4, RETURN: 5 };
const NAMES = Object.fromEntries(Object.entries(OPS).map(([k, v]) => [v, k]));
const STATUS = ['running', 'halted', 'runtime error'];

const PRESETS = {
  '1.2 + 3.4 * 5.6 (from main.c)': 'CONSTANT 1.2\nCONSTANT 3.4\nCONSTANT 5.6\nMULTIPLY\nADD\nRETURN',
  'operand order: 10 / 4': 'CONSTANT 10\nCONSTANT 4\nDIVIDE\nRETURN',
  'error: stack underflow': 'CONSTANT 2\nADD\nRETURN',
  'error: no RETURN': 'CONSTANT 1\nCONSTANT 2\nADD',
  'error: bad constant index': 'BYTE 0\nBYTE 200\nRETURN',
  'error: unknown opcode': 'CONSTANT 1\nBYTE 238\nRETURN',
  'divide by zero is IEEE, not an error': 'CONSTANT 1\nCONSTANT 0\nDIVIDE\nRETURN',
};

const $ = (id) => document.getElementById(id);
let vm, steps = 0, state = 'idle';

function assemble(text) {
  vm._neon_reset();
  const lines = text.split('\n');
  for (let n = 0; n < lines.length; n++) {
    const line = lines[n].replace(/[;#].*$/, '').trim();
    if (!line) continue;
    const [word, arg, extra] = line.split(/\s+/);
    const op = word.toUpperCase();
    const where = `line ${n + 1}: `;
    if (extra !== undefined) throw new Error(where + 'too many operands');
    if (op === 'BYTE') {
      const b = Number(arg);
      if (!Number.isInteger(b) || b < 0 || b > 255) throw new Error(where + 'BYTE needs an integer 0-255');
      vm._neon_write(b);
    } else if (op === 'CONSTANT') {
      const v = Number(arg);
      if (arg === undefined || Number.isNaN(v)) throw new Error(where + 'CONSTANT needs a number');
      const idx = vm._neon_add_constant(v);
      if (idx > 255) throw new Error(where + 'more than 256 constants; the operand is one byte');
      vm._neon_write(OPS.CONSTANT);
      vm._neon_write(idx);
    } else if (op in OPS) {
      if (arg !== undefined) throw new Error(where + `${op} takes no operand`);
      vm._neon_write(OPS[op]);
    } else {
      throw new Error(where + `unknown instruction "${word}"`);
    }
  }
  vm._neon_load();
}

// Shunting-yard: infix arithmetic to the VM's postfix instruction list.
function compileExpression(src) {
  const tokens = src.match(/\d*\.?\d+(?:e[+-]?\d+)?|[()+\-*/]/gi);
  if (!tokens || tokens.join('') !== src.replace(/\s+/g, '')) throw new Error('only numbers, + - * / and parentheses');
  const prec = { '+': 1, '-': 1, '*': 2, '/': 2 };
  const name = { '+': 'ADD', '-': 'SUBTRACT', '*': 'MULTIPLY', '/': 'DIVIDE' };
  const out = [], ops = [];
  let expectOperand = true;
  for (const t of tokens) {
    if (/\d/.test(t)) { out.push(`CONSTANT ${t}`); expectOperand = false; }
    else if (t === '(') { ops.push(t); expectOperand = true; }
    else if (t === ')') {
      while (ops.length && ops.at(-1) !== '(') out.push(name[ops.pop()]);
      if (!ops.length) throw new Error('unbalanced parentheses');
      ops.pop(); expectOperand = false;
    } else {
      if (expectOperand) throw new Error('unary operators are not supported');
      while (ops.length && ops.at(-1) !== '(' && prec[ops.at(-1)] >= prec[t]) out.push(name[ops.pop()]);
      ops.push(t); expectOperand = true;
    }
  }
  while (ops.length) { const o = ops.pop(); if (o === '(') throw new Error('unbalanced parentheses'); out.push(name[o]); }
  return out.concat('RETURN').join('\n');
}

function instructionStarts() {
  const starts = [], count = vm._neon_code_count();
  for (let i = 0; i < count;) { starts.push(i); i += vm._neon_code_at(i) === OPS.CONSTANT ? 2 : 1; }
  return starts;
}

function draw() {
  const count = vm._neon_code_count(), ip = vm._neon_ip();
  const starts = new Set(instructionStarts());
  const bytes = $('bytes'); bytes.textContent = '';
  for (let i = 0; i < count; i++) {
    const b = vm._neon_code_at(i), el = document.createElement('span');
    const isOp = starts.has(i);
    el.className = 'byte ' + (isOp ? 'op' : 'arg') + (i === ip && state !== 'idle' ? ' ip' : '');
    el.textContent = b.toString(16).padStart(2, '0');
    el.title = `byte ${i}: ${isOp ? (NAMES[b] ?? 'unknown opcode') : 'operand'}`;
    bytes.append(el);
  }
  $('byteCount').textContent = `(${count} bytes)`;

  const consts = $('constants'); consts.textContent = '';
  for (let i = 0; i < vm._neon_constant_count(); i++) {
    const el = document.createElement('span');
    el.className = 'byte'; el.textContent = `[${i}] ${vm._neon_constant_at(i)}`;
    consts.append(el);
  }

  const dis = $('dis'); dis.textContent = '';
  for (const s of starts) {
    const b = vm._neon_code_at(s), li = document.createElement('li');
    let text = `${String(s).padStart(4, '0')}  ${NAMES[b] ?? `?? (0x${b.toString(16)})`}`;
    if (b === OPS.CONSTANT && s + 1 < count) {
      const idx = vm._neon_code_at(s + 1);
      text += `  [${idx}]` + (idx < vm._neon_constant_count() ? ` = ${vm._neon_constant_at(idx)}` : ' (out of range)');
    }
    li.textContent = text;
    if (s === ip && state === 'running') li.className = 'cur';
    dis.append(li);
  }

  const stack = $('stack'); stack.textContent = '';
  const depth = vm._neon_stack_depth();
  for (let i = 0; i < depth; i++) {
    const el = document.createElement('div');
    el.className = 'slot';
    el.innerHTML = `<span class="muted">${i}</span><span></span>`;
    el.lastChild.textContent = vm._neon_stack_at(i);
    stack.append(el);
  }
  $('ip').textContent = ip; $('depth').textContent = depth; $('steps').textContent = steps;

  const status = $('status');
  if (state === 'halted') { status.className = 'status ok'; status.textContent = `halted · result ${vm._neon_result()}`; }
  else if (state === 'error') { status.className = 'status err'; status.textContent = `runtime error · ${vm.UTF8ToString(vm._neon_error())}`; }
  else if (state === 'running') { status.className = 'status'; status.textContent = ip === 0 && steps === 0 ? 'loaded · ready to step' : 'running'; }
  else { status.className = 'status muted'; status.textContent = 'assemble a program to begin'; }
  $('step').disabled = $('run').disabled = state !== 'running';
}

function doAssemble() {
  $('asmError').className = 'small err';
  $('asmError').textContent = '';
  try { assemble($('source').value); state = 'running'; }
  catch (e) { vm._neon_reset(); state = 'idle'; $('asmError').textContent = e.message; }
  steps = 0; draw();
}

function doStep() {
  const r = vm._neon_step(); steps++;
  state = r === 0 ? 'running' : r === 1 ? 'halted' : 'error';
  draw();
}

NeonVM().then((m) => {
  vm = m;
  $('stackMax').textContent = `(max ${vm._neon_stack_max()})`;
  const sel = $('preset');
  for (const name of Object.keys(PRESETS)) sel.append(new Option(name, name));
  sel.onchange = () => { $('source').value = PRESETS[sel.value]; doAssemble(); };
  $('source').value = PRESETS[sel.value];
  $('assemble').onclick = doAssemble;
  // Editing the source does not change the loaded chunk until it is assembled
  // again; say so rather than stepping the old program silently.
  $('source').addEventListener('input', () => {
    $('asmError').className = 'small muted';
    $('asmError').textContent = 'edited: assemble to load the new program';
  });
  $('source').addEventListener('keydown', (e) => {
    if (e.key === 'Enter' && (e.ctrlKey || e.metaKey)) { e.preventDefault(); doAssemble(); }
  });
  $('step').onclick = doStep;
  $('run').onclick = () => { let guard = 0; do { doStep(); } while (state === 'running' && ++guard < 100000); };
  $('compile').onclick = () => {
    try { $('source').value = compileExpression($('expr').value); doAssemble(); }
    catch (e) { $('asmError').textContent = 'expression: ' + e.message; }
  };
  doAssemble();
});
