const fs = require('fs');
const path = require('path');
const dir = process.argv[2];
const files = fs.readdirSync(dir).filter(f => f.endsWith('.jsonl'));

// Pull every StructuredOutput tool_use payload from all transcripts.
const payloads = [];
for (const fn of files) {
  let lines;
  try { lines = fs.readFileSync(path.join(dir, fn), 'utf8').trim().split('\n'); }
  catch { continue; }
  for (const line of lines) {
    let o; try { o = JSON.parse(line); } catch { continue; }
    const msg = o.message || o;
    if (!Array.isArray(msg.content)) continue;
    for (const c of msg.content) {
      if (c.type === 'tool_use' && c.name === 'StructuredOutput' && c.input) {
        payloads.push({ file: fn, ts: o.timestamp || '', input: c.input });
      }
    }
  }
}

// Classify by schema shape.
function classify(inp) {
  if ('python_equivalent' in inp || 'one_line_purpose' in inp) return 'extract';
  if ('verdict' in inp) return 'verify';
  if ('severity' in inp || 'port_file' in inp) return 'portcheck';
  return 'unknown';
}

// Coarse section key so re-runs of the same logical target collapse.
function sectionKey(target) {
  if (!target) return 'unknown';
  const t = target;
  let m;
  if ((m = t.match(/AUTO_APAX\[(\d)\/5\]/))) return 'AUTO_APAX_' + m[1];
  if ((m = t.match(/outlier_check\[(\d)\/4\]/))) return 'outlier_check_' + m[1];
  // probe_outlier_check sub-sections without [n/4] marker — bucket by focus
  if (/probe_outlier_check/.test(t)) {
    if (/reprobe loop|termination|failure/.test(t)) return 'outlier_check_3or4';
    if (/criterion|detection/.test(t)) return 'outlier_check_2';
    if (/L1-5000|mean|setup/.test(t)) return 'outlier_check_1';
    return 'outlier_check_misc';
  }
  if (/get_bst_time/.test(t)) return /5100|2\/2|continuation/.test(t) ? 'get_bst_time_2' : 'get_bst_time_1';
  if (/_handle_resault/.test(t)) return 'handle_resault';
  if (/fall_comp_diagonal/.test(t)) return 'fall_comp_diagonal';
  if (/fall_comp_axis/.test(t)) return 'fall_comp_axis';
  if (/exten_matx/.test(t)) return 'exten_matx';
  if (/SET_TEMP_NOT_LINEAR/.test(t)) return 'set_temp_not_linear';
  if (/prec_get_zeor_z/.test(t)) return 'prec_get_zeor_z';
  return t.slice(0, 40);
}

// Group: type -> sectionKey -> keep most complete (longest JSON).
const groups = {};
for (const p of payloads) {
  const type = classify(p.input);
  const key = sectionKey(p.input.target);
  const gk = type + '::' + key;
  const size = JSON.stringify(p.input).length;
  if (!groups[gk] || size > groups[gk].size) {
    groups[gk] = { type, key, size, ts: p.ts, input: p.input };
  }
}

const out = { extract: [], verify: [], portcheck: [], unknown: [] };
for (const gk in groups) out[groups[gk].type].push({ section: groups[gk].key, ...groups[gk].input });
for (const k in out) out[k].sort((a,b) => (a.section||'').localeCompare(b.section||''));

fs.writeFileSync('scratch/apax_harvest.json', JSON.stringify(out, null, 2));
console.log('payloads found:', payloads.length);
console.log('deduped: extract=%d verify=%d portcheck=%d unknown=%d',
  out.extract.length, out.verify.length, out.portcheck.length, out.unknown.length);
console.log('extract sections:', out.extract.map(e=>e.section).join(', '));
console.log('verify sections :', out.verify.map(e=>e.section).join(', '));
console.log('portcheck       :', out.portcheck.map(e=>e.section).join(', '));
