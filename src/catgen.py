# erzeugt catpre.h: Gruppen fuer die Samplesuche und die Namensteile, an denen sie erkannt werden.
# Klein geschrieben, _ am Anfang/Ende = dort muss das Wort aufhoeren. Der laengste Treffer gewinnt und verbraucht seine Buchstaben
# ("bassdrum" zaehlt nicht als Bass). '-' = Woerter, die nichts bedeuten (meist Namen von Spielen).
C=[
('-','','leader dreamer tennis georg whatthe lemmings fender_x jump_ digit digital beast barian dtrap hithouse hitit hitnot apidya unreal horses ballist madonna spielberg bombjack bellydance tombstone stranger strange strat_ strap landing_ triangleofdeath orange range_ arrange change chance pindream string_up grand_ stand_ sandman roman human_ german batman pacman woman_s ms-dos megadrive atomic customer bottom phantom tomorrow automat classic glasgow brassknuckle turrican chorus_line combat debate bate_ ebase database base_ mastertrack'),
('Kick','Bassdrum','bassdr bassdrum bassdrm basdrum basedrum basdr bdrum bdrm bdrim kickdrum kickdr kick kik_ _kik _bd _bd_ bd_ _bdr bumdrum basstrom basstrommel grossetrom kicktom'),
('Snare','Snare','snaredrum snaredr snare snair snar_ snaer sdrum sdrm _sd _sd_ sd_ _sn_ _snr snr_ rimshot rim_ _rim'),
('Hi-hat','HiHat','hihat hi-hat hi_hat highhat hit-hat hithat hhat hh_ _hh hhopen hhcl hhop openhat closehat closedhat hat_ _hat hats_ hhc_ hho_ chh_ ohh_ hihop'),
('Toms','Toms','_tom_ tom_ _tom tomtom tomdrum tomdru tomdr timtom toms_ lowtom hitom midtom'),
('Claps','Claps','clap handclap claps klatsch snap_ fingersnap'),
('Cymbal','Becken','cymbal cymb crash splash ride_ _ride ridecymbal becken cimbal zimbel china_'),
('Percussion','Percussion','percussion perc bongo conga cowbell cowbel shaker shake_ cabasa tambour tamb_ tambo timbal pauke kettledrum timpani timp_ _timp agogo claves clave_ maraca triangle triang woodbl woodblock guiro cuica holz kuhglocke steeldrum tabla gong taiko vibrasl kastag castan block'),
('Drums','Drums','drums drum trommel schlagzeug drumset dtom'),
('Loops & beats','Loops & Beats','loop drumloop beat break rhythm rythm groove scratch bpm rap_ jungle amen_'),
('Bass','Bass','bass _bas_ bas_ _bas _bss slapbass slap contrabass kontrabass'),
('Guitar','Gitarre','guitar guit gitar _gui gui_ _git_ distg disty distort overdr eguit banjo mandol ukule sitar powerch fender lespaul wahwah'),
('Piano','Piano','piano pian_ _pian _pia_ pia_ _pia klavier steinw _epia rhodes clavi klavi clav_ honky cembalo harpsi harpsichord spinet'),
('Organ','Orgel','organ orgel hammond _org_ _org org_ accordio akkordeo harmonium'),
('Strings','Streicher','strings string _str_ str_ strg strng _strin violin viol_ geige cello streich orchest orch_ _orch fiddle symph _stri strs pizzi koto harp_ harfe'),
('Brass','Bläser','brass trumpet trump trompet tromb posaun horn_ _horn horns saxo saxophone _sax sax_ fanfar tuba_ blech blaeser _bras hupe'),
('Flute','Flöten','flute floet flote flot_ flut_ panflute panfl _pan_ pipe_ pipes oboe klarin clarin fagott bassoon whistle whistl recorder shaku okarin ocarin dudel bagpip woodw'),
('Bells','Glocken','bells bell glock chime marimb xylo vibra vibes musicbox spieldose carill celest kalimb mallet tubul klong_ ding_ dingdong'),
('Choir','Chor','choir choirs chor_ chor chors _choi aah_ _aah ahh _ooh ooh_ heaven angel kyrie vocoder voco'),
('Voice','Stimme','voices voice voc_ _vox vox_ vocal _voi voi_ speak speec sprach laugh lach hey_ _hey yeah _yes_ shout schrei scream _cry cry_ _ugh ugh_ argh _aua _ouch hahaha haha _ha_ hello hallo girl man_ woman says_ saying _say say_ _come_ _you_ sings sing_ sing_ _wow wow_ _uh_ _huh huh_ _yo_ _go_ baby moan stoehn gasp yelp sigh talk welcome _oh_ oh_ ough kiss heh_ _hum hum_ hoho jubel haleluja'),
('Synth & lead','Synth & Lead','synth synt _syn syn_ moog analog analo juno jupit prophet _dx casio korg roland yamah arp_ _arp oberh _tb tb_ 303_ tyrell _poly square saw_ _saw sawt pulse minim kawai fairl acid matrix lead _led_ solo melod seq chip'),
('Pads','Flächen','_pad pad_ pads flaech atmo ambien sphere spacious space_ sweep fantas dream_ warm'),
('Chords','Akkorde','chords chord akkord accord chrd _maj maj_ maj _min_ min_ major minor moll dur_ akk_ _akk acc_ _acc amin cmin sus4 sus2 suspended'),
('Hits','Hits','_hit hit_ hits stab impact orkhit'),
('Effects','Effekte','_fx fx_ fx effect effe effek _eff eff_ noise laser laster explo boom zap shot gun_ _gun schuss bomb jump door tuer engine motor alarm siren sirene water wasser wind_ rain regen thunder donner sword schwert _step step_ steps phone telef beep bleep bubble blub klirr glass glas_ scherb crowd applau birds bird voegel dog cat_ _cat_ katze hund monster robot ufo rocket raket plane_ heli car_ _car_ train_ bang fall_ woosh swoosh whoosh zisch splat crunch punch machine bounce blast slam teleport powerup coin pling plop pop_ _pop_ klick click switch geschirr shockw ball_ bow_ metal glug tropfen klopfen buzz klong ping_ horse cow_ drip sonar lightning growl'),
]
import sys
P={};n=0
for i,(en,de,s) in enumerate(C):
    for t in s.split():
        a=t[0]=='_';b=t[-1]=='_';k=t.strip('_');v=(31 if i==0 else i-1)|a<<5|b<<6
        q=P.setdefault(k[0],{}).setdefault(k,[])
        q.append(v);n+=1
o=['/* erzeugt von catgen.py */','#define NCT %d'%(len(C)-1),'static const char*const ctN[NCT]={'+','.join('T2("%s","%s")'%(e,d) for e,d,_ in C[1:])+'};','/* je Anfangsbuchstabe: Kennbyte (Gruppe, Wortanfang 32, Wortende 64), Text, 0 ... 255 */','static const char ctP[]=']
I=[];at=0
for ch in 'abcdefghijklmnopqrstuvwxyz':
    I.append(at);L=[]
    for k in sorted(P.get(ch,{}),key=lambda k:(-len(k),k)):
        for v in P[ch][k]:
            L.append('"\\%03o" "%s\\0"'%(v,k));at+=len(k)+2
    o.append(' '+' '.join(L)+' "\\377"');at+=1
o[-1]+=';';o.append('static const u16 ctI[26]={'+','.join(map(str,I))+'};')
open('catpre.h','w',encoding='utf-8').write('\n'.join(o)+'\n');print(n,'Muster',at,'Bytes')
