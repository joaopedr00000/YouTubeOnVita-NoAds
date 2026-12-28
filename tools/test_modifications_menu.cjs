// Native menu regression checks (no VitaSDK required)
const fs=require('node:fs'), assert=require('node:assert/strict');
const c=fs.readFileSync('experiments/cobalt/vita/port_addons.cpp','utf8');
const media=fs.readFileSync('experiments/cobalt/vita/port_media_session.cpp','utf8');
for (const str of ['kPageTweaks','T("Tweaks", "Modificações")',
 'case 6: open_page(kPageTweaks);break;',
 'else if (g_page == kPageTweaks) open_page(kPageSettings);',
 'if(g_sel==0) toggle_adblock();','g_ytv_sponsorblock_mode,on,__ATOMIC_RELAXED',
 'if (g_page == kPageTweaks) return 4;']) assert.ok(c.includes(str),str);
assert.ok(!c.includes('kPageModifications'), 'old menu identifier must be gone');
assert.ok(c.includes('T("AdBlock (partial)", "AdBlock (parcial)")'), 'AdBlock switch visible');
assert.ok(c.includes('"SponsorBlock"'), 'SponsorBlock switch visible');
assert.ok(c.includes('g_ytv_adblock_enabled = 1'), 'current fork default remains enabled');
assert.ok(media.includes('g_ytv_sponsorblock_mode = 0'), 'SponsorBlock must default to off');
assert.ok(c.includes('adblock=%d') && c.includes('sponsorblock=%d'), 'both preferences persisted');
assert.ok(c.includes('T("Volume boost", "Ganho de volume")'), 'playback gain visible');
assert.ok(c.includes('g_ytv_volume_boost_pct=0'), 'gain is opt-in');
assert.ok(c.includes('volume_boost=%d') && c.includes('strstr(buf,"volume_boost=")'), 'gain persisted');
assert.ok(c.includes('g_page==kPageTweaks && g_sel<3') && c.includes('g_page==kPageTweaks && i<3'),
          'gain responds to buttons and touch');
console.log('PASS: Tweaks menu, toggles, persistence, and opt-in defaults');
