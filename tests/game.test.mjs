import test from 'node:test';import assert from 'node:assert/strict';import {ThreeScreen} from '../src/game.mjs';
const setup=()=>new ThreeScreen('admin-secret',()=>({col:2,row:1}));
test('privacy: TVとadminの初期JSONに秘密を含めない',()=>{const g=setup();for(const role of ['tv','admin']){const s=g.view(role);assert.equal(s.clueCol,undefined);assert.equal(s.clueRow,undefined);assert.equal(s.reveal,undefined);}});
test('privacy: GamePadとphoneへ片方の手がかりだけ',()=>{const g=setup();assert.equal(g.view('gamepad').clueCol,2);assert.equal(g.view('gamepad').clueRow,undefined);assert.equal(g.view('phone').clueRow,1);assert.equal(g.view('phone').clueCol,undefined);});
test('auth: playerトークン分離と偽token拒否',()=>{const g=setup();assert.equal(g.role(g.tokens.phone),'phone');assert.equal(g.role('invalid'),null);assert.notEqual(g.tokens.tv,g.tokens.gamepad);});
test('game: 二者が正解を選択・確定してwin',()=>{const g=setup();g.apply('gamepad',{action:'choose',value:2,seq:0});g.apply('phone',{action:'choose',value:1,seq:0});g.apply('gamepad',{action:'confirm',seq:1});assert.equal(g.phase,'playing');g.apply('phone',{action:'confirm',seq:1});assert.equal(g.phase,'won');assert.deepEqual(g.view('tv').reveal,{col:2,row:1});});
test('game: 不正解、round後の操作拒否、admin再開',()=>{const g=setup();g.apply('gamepad',{action:'confirm',seq:0});g.apply('phone',{action:'confirm',seq:0});assert.equal(g.phase,'miss');assert.throws(()=>g.apply('phone',{action:'choose',value:1,seq:1}));g.apply('admin',{action:'next',seq:0});assert.equal(g.phase,'playing');assert.equal(g.view('tv').reveal,undefined);});
test('auth: TVの操作とplayerのnextを拒否',()=>{const g=setup();assert.throws(()=>g.apply('tv',{action:'choose',value:0,seq:0}));assert.throws(()=>g.apply('phone',{action:'next',seq:0}));});
test('game: 順序逆転と不正valueを拒否',()=>{const g=setup();g.apply('phone',{action:'confirm',seq:5});assert.throws(()=>g.apply('phone',{action:'confirm',seq:5}));assert.throws(()=>g.apply('gamepad',{action:'choose',value:5,seq:0}));});
test('native: GamePad向け固定形式で行秘密を配らない',()=>{assert.equal(setup().native(),'V1 1 0 0 0 0 0 2 0\n');});

test('revision orders snapshots across roles and only advances for accepted actions',()=>{
 const game=new ThreeScreen('admin');
 assert.equal(game.view('phone').revision,0);
 game.apply('gamepad',{action:'choose',value:2,seq:0});
 assert.equal(game.view('phone').revision,1);
 assert.throws(()=>game.apply('gamepad',{action:'confirm',seq:0}));
 assert.equal(game.view('tv').revision,1);
 game.apply('phone',{action:'confirm',seq:0});
 assert.equal(game.view('gamepad').revision,2);
 game.apply('admin',{action:'next',seq:0});
 assert.equal(game.view('phone').revision,3);
});

test('an action sent in an earlier round is rejected before consuming its sequence',()=>{
 const game=new ThreeScreen('admin');game.apply('admin',{action:'next',seq:0});
 assert.throws(()=>game.apply('gamepad',{action:'choose',value:2,seq:0,round:1}),/ラウンド/);
 assert.equal(game.view('gamepad').nextSeq,0);assert.equal(game.view('gamepad').revision,1);
});
