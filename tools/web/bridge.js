/* GMLocale for HTML5: the C++ of the native platforms compiled to WebAssembly, plus this glue.
 * Made by tools/web/make_web.py: edit tools/web/bridge.js or the C++ sources, not GMLocale.js.
 *
 * GameMaker's functions pass numbers and strings. Numbers go straight in; strings are copied into WebAssembly's memory as
 * UTF-8, and returned strings out of it.
 *
 * The "system" formatters of a browser are its Intl objects (GMLocale_intl below): the C++ asks them through gmlc_js and uses
 * the CLDR data built into it when a browser can't answer.
 *
 * Contains SheenBidi 3.1.0, Copyright (C) 2014-2026 Muhammad Tayyab Akram, Apache License 2.0, and data from the Unicode
 * CLDR 49.1, Copyright (C) 1991-2025 Unicode, Inc., Unicode License v3. The full texts are in the extension's
 * LICENSE-THIRD-PARTY.txt.
 */
var GMLocale_intl = (function () {
    'use strict';
    var I = typeof Intl !== 'undefined' ? Intl : null;
    var cache = {};
    function keep(key, make) { var v = cache[key]; if (v === undefined) { try { v = make(); } catch (e) { v = null; } cache[key] = v; } return v; }
    function tags(t) { return t ? [t] : []; }
    var STYLES = ['full', 'long', 'medium', 'short'];
    var UNITS = ['year', 'quarter', 'month', 'week', 'day', 'hour', 'minute', 'second'];
    var compactWorks = (function () { try { return new I.NumberFormat('en', { notation: 'compact' }).format(1200) === '1.2K'; } catch (e) { return false; } })();
    var halfUp = (function () { try { return new I.NumberFormat('en', { maximumFractionDigits: 0, roundingMode: 'halfExpand' }).resolvedOptions().roundingMode === 'halfExpand'; } catch (e) { return false; } })();

    // Date parts without the time zone (GameMaker dates have none), and their spaces and empty brackets
    function noZone(parts) {
        var out = [], k;
        for (k = 0; k < parts.length; k++) {
            if (parts[k].type === 'timeZoneName') {
                if (out.length && out[out.length - 1].type === 'literal') out[out.length - 1] = { type: 'literal', value: out[out.length - 1].value.replace(/[\s\u00a0\u202f]+$/, '') };
                if (k + 1 < parts.length && parts[k + 1].type === 'literal') { parts[k + 1] = { type: 'literal', value: parts[k + 1].value.replace(/^[\s\u00a0\u202f]+/, '') }; }
                continue;
            }
            out.push(parts[k]);
        }
        return out.map(function (p) { return p.value; }).join('').replace(/\(\s*\)|\uFF08\s*\uFF09/g, '').replace(/^[\s\u00a0\u202f]+|[\s\u00a0\u202f,]+$/g, '');
    }
    // A CLDR skeleton ("yMMMd", "jm") as Intl options
    function skeletonOptions(s) {
        var o = { timeZone: 'UTC', calendar: 'gregory' }, m, re = /(.)\1*/g;
        while ((m = re.exec(s)) !== null) {
            var c = m[1], n = m[0].length;
            if (c === 'y') o.year = n === 2 ? '2-digit' : 'numeric';
            else if (c === 'M' || c === 'L') o.month = n === 1 ? 'numeric' : n === 2 ? '2-digit' : n === 3 ? 'short' : n === 4 ? 'long' : 'narrow';
            else if (c === 'd') o.day = n === 2 ? '2-digit' : 'numeric';
            else if (c === 'E' || c === 'c' || c === 'e') o.weekday = n === 4 ? 'long' : n >= 5 ? 'narrow' : 'short';
            else if (c === 'G') o.era = n === 4 ? 'long' : n === 5 ? 'narrow' : 'short';
            else if (c === 'h' || c === 'K') { o.hour = n === 2 ? '2-digit' : 'numeric'; o.hour12 = true; }
            else if (c === 'H' || c === 'k') { o.hour = n === 2 ? '2-digit' : 'numeric'; o.hour12 = false; }
            else if (c === 'j' || c === 'J' || c === 'C') o.hour = n === 2 ? '2-digit' : 'numeric';
            else if (c === 'm') o.minute = n === 2 ? '2-digit' : 'numeric';
            else if (c === 's') o.second = n === 2 ? '2-digit' : 'numeric';
            else if (c === 'S') o.fractionalSecondDigits = Math.min(3, n);
            else if (c === 'Q' || c === 'q' || c === 'w' || c === 'W' || c === 'D' || c === 'F' || c === 'u' || c === 'U') return null; // nothing in Intl
        }
        return o;
    }
    function numberOptions(f) {
        // tag, value, style, minInt, minFrac, maxFrac, maxSig, grouping, currency, display, accounting, sign, latin, defMin, defMax
        var style = +f[2], o = {}, minFrac = +f[4], maxFrac = +f[5], maxSig = +f[6], compact = style === 3 || style === 4;
        if (style === 1) o.style = 'percent';
        else if (style === 2) {
            o.style = 'currency'; o.currency = f[8];
            o.currencyDisplay = ['symbol', 'narrowSymbol', 'code', 'name'][+f[9]] || 'symbol';
            if (f[10] === '1') o.currencySign = 'accounting';
        } else if (compact) {
            if (!compactWorks) return null;
            o.notation = 'compact'; o.compactDisplay = style === 4 ? 'long' : 'short';
        } else if (style === 5) o.notation = 'scientific';
        if (maxSig > 0) { o.maximumSignificantDigits = maxSig; }
        else if (!compact || minFrac >= 0 || maxFrac >= 0) {
            var dMin = +f[13], dMax = +f[14];
            var mn = minFrac >= 0 ? minFrac : Math.min(dMin, maxFrac >= 0 ? maxFrac : dMin);
            var mx = maxFrac >= 0 ? maxFrac : Math.max(dMax, mn);
            if (mx < mn) mx = mn;
            o.minimumFractionDigits = mn; o.maximumFractionDigits = mx;
        }
        if (+f[3] > 1) o.minimumIntegerDigits = Math.min(21, +f[3]);
        if (f[7] === '0') o.useGrouping = false;
        o.signDisplay = ['auto', 'always', 'never', 'exceptZero'][+f[11]] || 'auto';
        if (f[12] === '1') o.numberingSystem = 'latn';
        if (halfUp) o.roundingMode = 'halfExpand';
        return o;
    }
    // op, fields: see lc_sys_web.cpp. Returns the answer, or null when the browser can't
    function run(op, f) {
        if (I === null) return null;
        switch (op) {
            case 0: return 'Browser Intl';
            case 1:
                var w = f[0];
                if (w === 'number' || w === 'currency') return I.NumberFormat ? '1' : '0';
                if (w === 'compact') return compactWorks ? '1' : '0';
                if (w === 'date') return I.DateTimeFormat && I.DateTimeFormat.prototype.formatToParts ? '1' : '0';
                if (w === 'relative') return I.RelativeTimeFormat ? '1' : '0';
                if (w === 'list') return I.ListFormat ? '1' : '0';
                if (w === 'collation') return I.Collator ? '1' : '0';
                if (w === 'display_name') return I.DisplayNames ? '1' : '0';
                return '0';
            case 2:
                var l = typeof navigator !== 'undefined' && navigator.languages && navigator.languages.length ? navigator.languages : [typeof navigator !== 'undefined' && navigator.language || 'en-US'];
                return Array.prototype.join.call(l, '\x1F');
            case 3:
                return typeof navigator !== 'undefined' && navigator.language ? navigator.language : new I.DateTimeFormat().resolvedOptions().locale;
            case 4:
                var o = numberOptions(f);
                if (o === null) return null;
                var nf = keep('n' + f.slice(2).join('|') + '|' + f[0], function () { return new I.NumberFormat(tags(f[0]), o); });
                return nf ? nf.format(+f[1]) : null;
            case 6:
                var ds = +f[2], ts = +f[3], d = { timeZone: 'UTC', calendar: 'gregory' };
                if (ds >= 0) d.dateStyle = STYLES[ds];
                if (ts >= 0) d.timeStyle = STYLES[ts];
                if (ds < 0 && ts < 0) return '';
                var df = keep('d' + ds + '|' + ts + '|' + f[0], function () { return new I.DateTimeFormat(tags(f[0]), d); });
                return df ? noZone(df.formatToParts(+f[1])) : null;
            case 7:
                var so = skeletonOptions(f[2]);
                if (so === null) return null;
                var sf = keep('s' + f[2] + '|' + f[0], function () { return new I.DateTimeFormat(tags(f[0]), so); });
                return sf ? noZone(sf.formatToParts(+f[1])) : null;
            case 8:
                var rf = keep('r' + f[3] + f[4] + '|' + f[0], function () { return new I.RelativeTimeFormat(tags(f[0]), { numeric: f[4] === '1' ? 'auto' : 'always', style: f[3] === '0' ? 'long' : 'short' }); });
                return rf ? rf.format(+f[1], UNITS[+f[2]]) : null;
            case 9:
                var ty = +f[1];
                var lf = keep('l' + ty + '|' + f[0], function () { return new I.ListFormat(tags(f[0]), { type: ty === 1 ? 'disjunction' : ty === 2 ? 'unit' : 'conjunction', style: ty === 2 || ty === 3 ? 'short' : 'long' }); });
                return lf ? lf.format(f.slice(2)) : null;
            case 10:
                var cf = keep('c' + f[3] + f[4] + '|' + f[0], function () { return new I.Collator(tags(f[0]), { sensitivity: ['base', 'accent', 'variant'][+f[3]] || 'variant', numeric: f[4] === '1', usage: 'sort' }); });
                return cf ? String(cf.compare(f[1], f[2])) : null;
            case 11:
                var dn = keep('dn|' + f[1], function () { return new I.DisplayNames(tags(f[1]), { type: 'language' }); });
                return dn ? dn.of(f[0]) || null : null;
        }
        return null;
    }
    return { run: run };
})();

var GMLocale_wasm = (function () {
    'use strict';
    var RET = 1024; // bytes copied back for a returned struct: more than the largest one
    var E = null, u8 = null, dv = null, error = '';
    var events = 0, eventsSize = 0;
    var args = 0, argsSize = 0, ret = 0, texts = [];
    var pool = [], queued = 0; // [address, capacity, ArrayBuffer, size] for each buffer of the coming call
    var enc = new TextEncoder(), dec = new TextDecoder('utf-8');

    function mem() {
        if (u8 === null || u8.buffer !== E.memory.buffer) { u8 = new Uint8Array(E.memory.buffer); dv = new DataView(E.memory.buffer); }
        return u8;
    }
    function find(p) {
        for (var i = 0; i < queued; i++) { var r = pool[i]; if (p >= r[0] && p <= r[0] + r[3]) return r; }
        return null;
    }
    function string(p) {
        var m = mem(), e = p;
        while (m[e] !== 0) e++;
        return e === p ? '' : dec.decode(m.subarray(p, e));
    }
    // What the module needs from JavaScript
    function runtime(memory, hooks) {
        var dec = new TextDecoder('utf-8');
        function clock() { return typeof performance !== 'undefined' ? performance.now() : Date.now(); }
        var known = {
            emscripten_get_now: clock,
            clock_time_get: function (id, precision, out) { new DataView(memory()).setBigUint64(out, BigInt(Math.round(clock() * 1e6)), true); return 0; },
            fd_write: function (fd, iov, n, out) {
                var m = memory(), dv = new DataView(m), s = '', total = 0;
                for (var i = 0; i < n; i++) { var p = dv.getUint32(iov + i * 8, true), l = dv.getUint32(iov + i * 8 + 4, true); s += dec.decode(new Uint8Array(m, p, l)); total += l; }
                dv.setUint32(out, total, true); if (s.trim() !== '') console.log('GMLocale: ' + s); return 0;
            },
            proc_exit: function (c) { throw new Error('GMLocale: the WebAssembly module stopped with code ' + c); }
        };
        for (var k in hooks) known[k] = hooks[k];
        // Everything else the C library names (files, environment...) is never used: 52 is "not supported"
        return function (module) {
            var o = {};
            WebAssembly.Module.imports(module).forEach(function (i) {
                if (!o[i.module]) o[i.module] = {};
                if (i.kind === 'function') o[i.module][i.name] = known[i.name] || function () { return 52; };
            });
            return o;
        };
    }
    var imports = runtime(function () { return E.memory.buffer; }, {
        // the system side (lc_sys_web.cpp): the answer as UTF-8 in out, its length; -1: the browser can't; -(length + 2): out is too small
        gmlc_js: function (op, inp, inLen, out, cap) {
            var m = new Uint8Array(E.memory.buffer), r;
            try { r = GMLocale_intl.run(op, dec.decode(m.subarray(inp, inp + inLen)).split('\x1F')); } catch (e) { r = null; }
            if (r === null || r === undefined) return -1;
            var b = enc.encode(String(r));
            if (b.length > cap) return -(b.length + 2);
            new Uint8Array(E.memory.buffer).set(b, out);
            return b.length;
        },
        emscripten_notify_memory_growth: function () { u8 = null; }
    });
    function start(instance) {
        E = instance.exports;
        if (E._initialize) E._initialize();
        ret = E.malloc(8192);
    }
    function bytes(b64) {
        var s = atob(b64), b = new Uint8Array(s.length);
        for (var i = 0; i < s.length; i++) b[i] = s.charCodeAt(i);
        return b;
    }
    // Raw deflate (RFC 1951). The browser's own DecompressionStream can't be waited for, and the game starts right away
    function inflate(src, size) {
        var out = new Uint8Array(size), o = 0, i = 0, hold = 0, have = 0;
        function bits(n) {
            while (have < n) { hold |= src[i++] << have; have += 8; }
            var v = hold & ((1 << n) - 1);
            hold >>>= n; have -= n;
            return v;
        }
        function tree(lengths) {
            var count = new Uint16Array(16), next = new Uint16Array(16), symbols = new Uint16Array(lengths.length), k;
            for (k = 0; k < lengths.length; k++) count[lengths[k]]++;
            count[0] = 0;
            for (k = 1; k < 16; k++) next[k] = next[k - 1] + count[k - 1];
            for (k = 0; k < lengths.length; k++) if (lengths[k]) symbols[next[lengths[k]]++] = k;
            return { count: count, symbols: symbols };
        }
        function symbol(t) {
            var code = 0, first = 0, index = 0;
            for (var n = 1; n < 16; n++) {
                if (have === 0) { hold = src[i++]; have = 8; }
                code |= hold & 1; hold >>>= 1; have--;
                var c = t.count[n];
                if (code - c < first) return t.symbols[index + code - first];
                index += c; first = (first + c) << 1; code <<= 1;
            }
            throw new Error('damaged data');
        }
        var lenBase = [3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31, 35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258];
        var lenBits = [0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0];
        var order = [16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15];
        var last, type, lit, dist, k;
        do {
            last = bits(1); type = bits(2);
            if (type === 0) {
                hold = have = 0;
                var n = src[i] | src[i + 1] << 8; i += 4;
                out.set(src.subarray(i, i + n), o); o += n; i += n;
                continue;
            }
            if (type === 1) {
                var f = new Uint8Array(288);
                f.fill(8, 0, 144); f.fill(9, 144, 256); f.fill(7, 256, 280); f.fill(8, 280, 288);
                lit = tree(f); dist = tree(new Uint8Array(30).fill(5));
            } else {
                var nl = bits(5) + 257, nd = bits(5) + 1, nc = bits(4) + 4, cl = new Uint8Array(19), all = new Uint8Array(nl + nd);
                for (k = 0; k < nc; k++) cl[order[k]] = bits(3);
                var ct = tree(cl);
                for (k = 0; k < nl + nd;) {
                    var s = symbol(ct);
                    if (s < 16) all[k++] = s;
                    else { var v = s === 16 ? all[k - 1] : 0, r = s === 16 ? 3 + bits(2) : s === 17 ? 3 + bits(3) : 11 + bits(7); while (r--) all[k++] = v; }
                }
                lit = tree(all.subarray(0, nl)); dist = tree(all.subarray(nl));
            }
            for (;;) {
                var y = symbol(lit);
                if (y < 256) { out[o++] = y; continue; }
                if (y === 256) break;
                var len = lenBase[y - 257] + bits(lenBits[y - 257]), d = symbol(dist);
                var eb = d < 4 ? 0 : (d >> 1) - 1, back = d < 4 ? d + 1 : ((2 + (d & 1)) << eb) + 1 + bits(eb);
                while (len--) { out[o] = out[o - back]; o++; }
            }
        } while (!last);
        if (o !== size) throw new Error('damaged data');
        return out;
    }
    function failed(e) { error = String(e); console.error('GMLocale: WebAssembly did not start (' + error + '). It needs a browser of 2023 or later.'); }
    function load(b64, size) {
        if (typeof WebAssembly === 'undefined') { failed('no WebAssembly'); return; }
        var code;
        try { code = inflate(bytes(b64), size); } catch (e) { failed(e); return; }
        try {
            var m = new WebAssembly.Module(code);
            start(new WebAssembly.Instance(m, imports(m)));
        } catch (e) {
            // Some browsers refuse to compile on the main thread: locale_is_ready() turns true a moment later
            WebAssembly.compile(code).then(function (m) { return WebAssembly.instantiate(m, imports(m)).then(start); }).catch(failed);
        }
    }

    return {
        load: load,
        // GameMaker's numbers; an instance id or another reference is an object here: { type, value }
        num: function (v) { return typeof v === 'number' ? v : v !== null && typeof v === 'object' && typeof v.value === 'number' ? v.value : Number(v); },
        ready: function () { return E !== null; },
        exports: function () { return E; },
        queue: function (ab, size) {
            if (E === null) return 0;
            size = Math.min(size, ab.byteLength);
            // the same buffer twice in one call (source and destination): the same copy, so that overlapping parts are noticed
            for (var i = 0; i < queued; i++) if (pool[i][2] === ab && pool[i][3] === size) { E.__EXT_NATIVE__GMLocale_queue_buffer(pool[i][0], size); return 1; }
            var r = pool[queued];
            if (!r) r = pool[queued] = [0, 0, null, 0];
            if (r[1] < size || r[0] === 0) {
                if (r[0]) E.free(r[0]);
                r[1] = Math.max(size + (size >> 1), 4096);
                r[0] = E.malloc(r[1]);
            }
            r[2] = ab; r[3] = size;
            queued++;
            E.__EXT_NATIVE__GMLocale_queue_buffer(r[0], size);
            return 1;
        },
        // f(args, length[, result, length]): a packed call
        packed: function (f, ab, n, rab, rn) {
            if (argsSize < n || args === 0) { if (args) E.free(args); argsSize = Math.max(n * 2, 4096); args = E.malloc(argsSize); }
            mem().set(new Uint8Array(ab, 0, n), args);
            try {
                var v = rab ? f(args, n, ret, rn) : f(args, n);
                if (rab) this.result(rab, rn);
                return v;
            } finally {
                while (queued > 0) pool[--queued][2] = null;
            }
        },
        // the callbacks that wait: n bytes, or less than 0 when they need a larger buffer
        events: function (ab, size) {
            if (E === null) return 0;
            if (size > eventsSize) { if (events) E.free(events); eventsSize = size; events = E.malloc(size); }
            var n = E.__EXT_NATIVE__GMLocale_invocation_handler(events, size);
            if (n > 0) new Uint8Array(ab, 0, n).set(mem().subarray(events, events + n));
            return n;
        },
        ret: function () { return ret; },
        result: function (ab, n) { n = Math.min(n, RET, ab.byteLength); new Uint8Array(ab, 0, n).set(mem().subarray(ret, ret + n)); },
        string: string,
        // k: which argument it is. Each has memory of its own, so one call can take several texts
        text: function (s, k) {
            var b = enc.encode(s === undefined || s === null ? '' : String(s)), x = texts[k] || (texts[k] = { p: 0, size: 0 });
            if (x.size <= b.length) { if (x.p) E.free(x.p); x.size = b.length * 2 + 64; x.p = E.malloc(x.size); }
            var m = mem(); m.set(b, x.p); m[x.p + b.length] = 0;
            return x.p;
        }
    };
})();

