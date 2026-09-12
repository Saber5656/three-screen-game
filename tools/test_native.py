from pathlib import Path
import shutil,subprocess,tempfile,sys
p=Path(__file__).resolve().parents[1];cc=shutil.which('cc') or shutil.which('gcc') or shutil.which('clang')
if not cc:sys.exit('C compiler unavailable: NOT RUN')
with tempfile.TemporaryDirectory() as t:
 out=Path(t)/'protocol_test';subprocess.run([cc,'-std=c11','-Wall','-Wextra','-Werror','-pedantic','-fsanitize=undefined','-fno-sanitize-recover=all',str(p/'native/host_test.c'),'-o',str(out)],check=True);subprocess.run([str(out)],check=True)
