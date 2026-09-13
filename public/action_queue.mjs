// Serialize player intent and ignore late snapshots from earlier revisions.
export function createActionQueue(send,refresh,onState=()=>{}) {
 let current={round:1,revision:0,nextSeq:0},tail=Promise.resolve(),active=true;
 function accept(state){
  if(!active||state.revision<current.revision)return false;
  current={...state};onState(state);return true;
 }
 function action(action,extra={}){
  const intendedRound=current.round;
  const operation=tail.then(async()=>{
   if(!active)throw new Error('接続が切り替わったため操作を中止しました');
   if(current.round!==intendedRound)throw new Error('ラウンドが変わりました。画面を確認してもう一度操作してください');
   try{const state=await send({action,...extra,round:intendedRound,seq:current.nextSeq});accept(state);return state;}
   catch(error){try{accept(await refresh());}catch{}throw error;}
  });
  tail=operation.catch(()=>{});return operation;
 }
 return {accept,action,close(){active=false;}};
}
