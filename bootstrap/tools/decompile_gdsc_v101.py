#!/usr/bin/env python3
"""Reconstruct readable GDScript from Godot GDSC v101 token buffers.

Conservative parser: rejects unsupported Variant constants and malformed
payloads. It restores tokens and source positions; comments and original
formatting are not stored in GDSC.
"""
from __future__ import annotations
import argparse, json, math, shutil, struct, subprocess
from pathlib import Path
TOK = "EMPTY ANNOTATION IDENTIFIER LITERAL LESS LESS_EQUAL GREATER GREATER_EQUAL EQUAL_EQUAL BANG_EQUAL AND OR NOT AMPERSAND_AMPERSAND PIPE_PIPE BANG AMPERSAND PIPE TILDE CARET LESS_LESS GREATER_GREATER PLUS MINUS STAR STAR_STAR SLASH PERCENT EQUAL PLUS_EQUAL MINUS_EQUAL STAR_EQUAL STAR_STAR_EQUAL SLASH_EQUAL PERCENT_EQUAL LESS_LESS_EQUAL GREATER_GREATER_EQUAL AMPERSAND_EQUAL PIPE_EQUAL CARET_EQUAL IF ELIF ELSE FOR WHILE BREAK CONTINUE PASS RETURN MATCH WHEN AS ASSERT AWAIT BREAKPOINT CLASS CLASS_NAME CONST ENUM EXTENDS FUNC IN IS NAMESPACE PRELOAD SELF SIGNAL STATIC SUPER TRAIT VAR VOID YIELD BRACKET_OPEN BRACKET_CLOSE BRACE_OPEN BRACE_CLOSE PARENTHESIS_OPEN PARENTHESIS_CLOSE COMMA SEMICOLON PERIOD PERIOD_PERIOD PERIOD_PERIOD_PERIOD COLON DOLLAR FORWARD_ARROW UNDERSCORE NEWLINE INDENT DEDENT CONST_PI CONST_TAU CONST_INF CONST_NAN VCS_CONFLICT_MARKER BACKTICK QUESTION_MARK ERROR TK_EOF".split()
KEYWORDS={x:x.lower() for x in "IF ELIF ELSE FOR WHILE BREAK CONTINUE PASS RETURN MATCH WHEN AS ASSERT AWAIT BREAKPOINT CLASS CLASS_NAME CONST ENUM EXTENDS FUNC IN IS NAMESPACE PRELOAD SELF SIGNAL STATIC SUPER TRAIT VAR VOID YIELD".split()}
PUNCT=dict(zip("BRACKET_OPEN BRACKET_CLOSE BRACE_OPEN BRACE_CLOSE PARENTHESIS_OPEN PARENTHESIS_CLOSE COMMA SEMICOLON PERIOD PERIOD_PERIOD PERIOD_PERIOD_PERIOD COLON DOLLAR FORWARD_ARROW UNDERSCORE".split(),"[ ] { } ( ) , ; . .. ... : $ -> _".split()))
PUNCT.update(dict(zip("LESS LESS_EQUAL GREATER GREATER_EQUAL EQUAL_EQUAL BANG_EQUAL AND OR NOT AMPERSAND PIPE TILDE CARET LESS_LESS GREATER_GREATER PLUS MINUS STAR STAR_STAR SLASH PERCENT EQUAL PLUS_EQUAL MINUS_EQUAL STAR_EQUAL STAR_STAR_EQUAL SLASH_EQUAL PERCENT_EQUAL LESS_LESS_EQUAL GREATER_GREATER_EQUAL AMPERSAND_EQUAL PIPE_EQUAL CARET_EQUAL AMPERSAND_AMPERSAND PIPE_PIPE BANG QUESTION_MARK".split(),"< <= > >= == != and or not & | ~ ^ << >> + - * ** / % = += -= *= **= /= %= <<= >>= &= |= ^= && || ! ?".split())))
OPS=set(":= : = + - * / % ** == != < > <= >= and or as is -> += -= *= /= %= **= <<= >>= &= |= ^= ?".split())
def u32(b,p): return struct.unpack_from('<I',b,p)[0]
def read_string(b,p):
 n=u32(b,p);p+=4;raw=b[p:p+n];p=(p+n+3)&~3
 return raw.rstrip(b'\0').decode('utf-8','replace'),p
def read_variant(b,p):
 h=u32(b,p);p+=4;t=h&255;flags=(h>>16)&255
 if t==0:return None,p
 if t==1:return bool(u32(b,p)),p+4
 if t==2:return (struct.unpack_from('<q',b,p)[0],p+8) if flags&1 else (struct.unpack_from('<i',b,p)[0],p+4)
 if t==3:return (struct.unpack_from('<d',b,p)[0],p+8) if flags&1 else (struct.unpack_from('<f',b,p)[0],p+4)
 if t in (4,21):
  v,p=read_string(b,p);return (('STRINGNAME',v) if t==21 else v),p
 if t==22:
  nf=u32(b,p);p+=4;nc=nf&0x7fffffff;sc=u32(b,p);p+=4;flags=u32(b,p);p+=4;names=[]
  for _ in range(nc+sc):v,p=read_string(b,p);names.append(v)
  path='/'.join(names[:nc])+(':'+':'.join(names[nc:]) if sc else '')
  if flags&1 and not path.startswith('/'):path='/'+path
  return ('NODEPATH',path),p
 raise ValueError(f'unsupported Variant constant type {t}')
def decode(path):
 d=path.read_bytes()
 if d[:4]!=b'GDSC' or len(d)<12:raise ValueError('bad GDSC header')
 if u32(d,4)!=101:raise ValueError(f'unsupported GDSC version {u32(d,4)}')
 size=u32(d,8);b=d[12:]
 if size:
  if not shutil.which('zstd'):raise ValueError('zstd not installed')
  r=subprocess.run(['zstd','-q','-d','-c'],input=b,stdout=subprocess.PIPE,stderr=subprocess.PIPE)
  if r.returncode:raise ValueError(r.stderr.decode('utf-8','replace'))
  b=r.stdout
  if len(b)!=size:raise ValueError('decompressed length mismatch')
 if len(b)<16:raise ValueError('short GDSC payload')
 ni,nc,nl,nt=struct.unpack_from('<4I',b,0);p=16;ids=[]
 for _ in range(ni):
  n=u32(b,p);p+=4;chars=[]
  for j in range(n):chars.append(chr(struct.unpack('<I',bytes(x^0xB6 for x in b[p+4*j:p+4*j+4]))[0]))
  p+=4*n;ids.append(''.join(chars))
 const=[]
 for _ in range(nc):v,p=read_variant(b,p);const.append(v)
 lm={}
 for _ in range(nl):i,v=struct.unpack_from('<II',b,p);p+=8;lm[i]=v
 cm={}
 for _ in range(nl):i,v=struct.unpack_from('<II',b,p);p+=8;cm[i]=v
 toks=[]
 for i in range(nt):
  w,line=struct.unpack_from('<II',b,p);p+=8;t=w&127;a=w>>8
  if t>=len(TOK):raise ValueError(f'invalid token type {t} at {i}')
  toks.append((t,a,line,cm.get(i)))
 if p!=len(b):raise ValueError(f'{len(b)-p} trailing payload bytes')
 return ids,const,lm,cm,toks
def quote(s):return '"'+s.replace('\\','\\\\').replace('"','\\"').replace('\n','\\n').replace('\r','\\r').replace('\t','\\t')+'"'
def token_text(t,ids,const):
 typ,arg,_,_=t;n=TOK[typ]
 if n in ('ANNOTATION','IDENTIFIER'):return ids[arg]
 if n=='LITERAL':
  v=const[arg]
  if isinstance(v,tuple) and v[0]=='STRINGNAME':return '&'+quote(v[1])
  if isinstance(v,tuple) and v[0]=='NODEPATH':return '^'+quote(v[1])
  if isinstance(v,str):return quote(v)
  if v is True:return 'true'
  if v is False:return 'false'
  if v is None:return 'null'
  if isinstance(v,float) and math.isnan(v):return 'NAN'
  return repr(v)
 if n in KEYWORDS:return KEYWORDS[n]
 if n in PUNCT:return PUNCT[n]
 if n in ('EMPTY','NEWLINE','INDENT','DEDENT','TK_EOF'):return ''
 return n.lower()
def needs_space(prev,cur):
 if not prev:return False
 if cur in (')',']','}',',',';','.', '..',':'):return False
 if prev in ('(','[','{','.', '..','$','%'):return False
 if cur=='%':return prev not in ('','(','[','{','.','..','$')
 if cur=='(':return prev in {'if','for','while','match','assert','await','return'}
 if prev==',':return True
 if prev in OPS or cur in OPS:return True
 return (prev[-1:].isalnum() or prev[-1:] in '_"\'') and (cur[:1].isalnum() or cur[:1] in '_"\'@')
def reconstruct(ids,const,lm,cm,toks):
 out=[];physical=1;prev='';nodepath=False;emitted=False
 for i,t in enumerate(toks):
  s=token_text(t,ids,const)
  if not s:continue
  line=t[2]
  if line>physical:
   delta=line-physical
   if not emitted:physical=line
   elif i in cm:out.append('\n'*delta);physical=line;out.append(' '*max(0,cm[i]-1));prev='';nodepath=False
   else:
    out.append(' \\\n');physical+=1
    if delta>1:out.append('\n'*(delta-1));physical+=delta-1
  if s=='$':
   if prev in (':=','=','+=','-=','*=','/=','%=','**='):out.append(' ')
   nodepath=True
  elif nodepath and (s=='/' or TOK[t[0]]=='IDENTIFIER'):pass
  elif nodepath:
   if needs_space(prev,s):out.append(' ')
   nodepath=False
  elif needs_space(prev,s):out.append(' ')
  out.append(s);prev=s;emitted=True
 out.append('\n');return ''.join(out)
def main():
 ap=argparse.ArgumentParser(description=__doc__);ap.add_argument('source');ap.add_argument('output');a=ap.parse_args()
 src=Path(a.source);out=Path(a.output);files=[src] if src.is_file() else sorted(src.rglob('*.gdc'));ok=[];bad=[]
 for f in files:
  try:
   ids,c,lm,cm,t=decode(f);text=reconstruct(ids,c,lm,cm,t);rel=Path(f.name) if src.is_file() else f.relative_to(src)
   dest=out/rel.with_suffix('.gd');dest.parent.mkdir(parents=True,exist_ok=True);dest.write_text(text)
   ok.append({'source':str(rel),'output':str(dest.relative_to(out)),'identifiers':len(ids),'constants':len(c),'tokens':len(t)})
  except Exception as e:bad.append({'source':str(f),'error':str(e)})
 out.mkdir(parents=True,exist_ok=True)
 (out/'decompile_manifest.json').write_text(json.dumps({'format':'GDSC v101','success':len(ok),'failures':len(bad),'results':ok,'errors':bad},indent=2)+'\n')
 print(f'Decompiled: {len(ok)}/{len(files)} | failures: {len(bad)}')
 for e in bad[:15]:print('FAIL',e['source'],e['error'])
 return 1 if bad else 0
if __name__=='__main__':raise SystemExit(main())
