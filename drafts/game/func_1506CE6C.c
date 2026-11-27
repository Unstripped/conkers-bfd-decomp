// func_1506CE6C (src/game/game_981E0.c): stage 1: score=none; not compiled, decode skeleton in header comment; needs jump table jtbl_80099CE8_game (18 entries, 8 case bodies, rodata placement by lead); m2c fails without the table.
/* stage 1 skeleton, NOT compiled. Decoded from asm: frame 0xA0, locals f88=0, f94=45.0f, f8C=D_80099CD8, f7C=0.5f,
 * f90=(f32)(*(u16*)(actor+0x7A)+0x4000)*(360/65536), P(0x50)=0, A(0x54)=0, idx=-1, flag=0, cmd=commandArg.
 * cmd 5/9/10 -> idx=3. idx!=-1: p=actor->0x1D4; if p: func_150A7960(p+idx*64,0,0,1.0f,&v70,&v6c,&v68), v70-=p[0x30],v6c-=p[0x34],v68-=p[0x38],
 * r1=func_150484A0(v70,v68), r2=func_150484A0(v6c,sqrtf(v70*v70+v68*v68)); f90=r1*D_80099CDC; f94=r2*D_80099CDC; each >180 -> -360; goto switch.
 * idx==-1: q=actor->0x318; if q && q->0x2C==0x100: piecewise f94 from q->0x780 (D_80099CE0/CE4, 0.5/-0.5, 7.0f, 1.41f...) else f94=-(f32)(s8)actor[0x1D1].
 * switch (cmd-1) (u32 <0x12, jump table jtbl_80099CE8_game at 0x80099CE8, 8 case bodies setting f88/f8C/f94/f7C/A/flag/P, case with D_800CC5EC+0xE8 call func_15145974(&f90,&f94)).
 * tail: func_1505A184((u16)(f94*D_80099D40), f8C, &f80, &f84, &f78...), f80=-f80, func_1506C460(f90,f84,f80bits,f88,100,cmd,f7C,0,P,A,flag).
 * Table values not recovered (main-segment data is RZIP-compressed; read from build/game-integrated/us/game.code.bin or the decompressed main image). */
void func_1506CE6C(void);
