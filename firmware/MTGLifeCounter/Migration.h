#pragma once
#include "MagicCore.h"
namespace LegacyV2 {
#include "LegacyV2.h"
}
inline bool migrateV2(const LegacyV2::SavedMatch &old,Match &out){
  if(!LegacyV2::validSaved(old))return false;
  newMatch(out,old.match.players,40);
  out.active=old.match.active;out.gameMs=old.match.gameMs;out.turnMs=old.match.turnMs;
  out.roundNumber=(old.match.turnNumber-1)/old.match.players+1;
  for(int p=0;p<4;p++){
    out.life[p]=old.match.life[p];out.color[p]=old.match.color[p];out.turns[p]=old.match.turns[p];out.playerMs[p]=old.match.playerMs[p];
    int total=0;for(int q=0;q<4;q++){
      total+=old.match.poison[p][q];
      for(int c=0;c<2;c++)out.commander[p][q][c]=old.match.commander[p][q][c];
    }
    out.poison[p]=total>999?999:total;
  }
  return validMatch(out);
}

namespace LegacyV3 {
#include "LegacyV3.h"
}
inline bool migrateV3(const LegacyV3::SavedMatch &old,Match &out){
  if(!LegacyV3::validSaved(old))return false;
  const auto &s=old.match;newMatch(out,s.players,40);
  out.active=s.active;out.roundNumber=s.roundNumber;out.gameMs=s.gameMs;out.turnMs=s.turnMs;
  for(int p=0;p<4;p++){
    out.color[p]=s.color[p];out.life[p]=s.life[p];out.poison[p]=s.poison[p];
    out.turns[p]=s.turns[p];out.playerMs[p]=s.playerMs[p];
    for(int q=0;q<4;q++)for(int c=0;c<2;c++)out.commander[p][q][c]=s.commander[p][q][c];
  }
  return validMatch(out);
}
