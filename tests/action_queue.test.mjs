import test from 'node:test';
import assert from 'node:assert/strict';
import {createActionQueue} from '../public/action_queue.mjs';
const state=(revision,nextSeq,round=1)=>({revision,nextSeq,round});
const turn=()=>new Promise(resolve=>setImmediate(resolve));

test('selection completes before confirmation and each uses the next accepted sequence',async()=>{
 let release;const first=new Promise(resolve=>release=resolve);const sent=[];
 const q=createActionQueue(async value=>{sent.push(value);if(sent.length===1)await first;return state(value.seq+1,value.seq+1);},async()=>state(0,0));
 const a=q.action('choose',{value:2}),b=q.action('confirm');await turn();
 assert.equal(sent.length,1);release();await Promise.all([a,b]);
 assert.deepEqual(sent.map(x=>[x.action,x.seq]),[['choose',0],['confirm',1]]);
});
test('after rejected action refreshes server sequence for the next operation',async()=>{
 const sent=[];let calls=0;
 const q=createActionQueue(async value=>{sent.push(value);if(!calls++)throw new Error('conflict');return state(6,9);},async()=>state(5,8));
 await assert.rejects(q.action('choose',{value:1}),/conflict/);await q.action('confirm');assert.equal(sent[1].seq,8);
});
test('older polling response cannot overwrite the accepted state',()=>{
 const drawn=[];const q=createActionQueue(async()=>{},async()=>{},s=>drawn.push(s));
 q.accept(state(5,2));assert.equal(q.accept(state(4,2)),false);assert.equal(drawn.length,1);
});
test('a queued action from an old round is not applied to the new round',async()=>{
 let release;const first=new Promise(resolve=>release=resolve);const sent=[];
 const q=createActionQueue(async value=>{sent.push(value);await first;return state(1,1);},async()=>state(2,1,2));
 const a=q.action('choose',{value:1}),b=q.action('confirm');const rejected=assert.rejects(b,/ラウンド/);
 await turn();q.accept(state(2,1,2));release();await a;await rejected;assert.equal(sent.length,1);
});

test('closing an old connection cancels queued actions and late state rendering',async()=>{
 let release;const first=new Promise(resolve=>release=resolve);const sent=[],drawn=[];
 const q=createActionQueue(async value=>{sent.push(value);await first;return state(1,1);},async()=>state(1,1),s=>drawn.push(s));
 const a=q.action('choose',{value:1}),b=q.action('confirm');const rejected=assert.rejects(b,/接続/);
 await turn();q.close();release();await a;await rejected;assert.equal(sent.length,1);assert.equal(drawn.length,0);
});
