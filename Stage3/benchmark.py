import argparse, csv, hashlib, pathlib, re, subprocess, platform
p = argparse.ArgumentParser()
p.add_argument("--serial", required=True)
p.add_argument("--parallel", required=True)
p.add_argument("--widths", nargs="+", type=int, default=[200,400,800])
p.add_argument("--threads", nargs="+", type=int, default=[1,2,4,8])
p.add_argument("--schedules", nargs="+", choices=["static","dynamic","guided"], default=["static","dynamic","guided"])
p.add_argument("--repeats", type=int, default=5)
p.add_argument("--output", default="results.csv")
a = p.parse_args()
if a.repeats < 1 or min(a.widths+a.threads) < 1:
    p.error("positive widths, threads and repeats required")
def run(exe,w,t,s):
    proc = subprocess.run([str(pathlib.Path(exe).resolve()),str(w),str(t),s],capture_output=True,check=True)
    log = proc.stderr.decode()
    def value(pattern):
        return re.search(pattern,log).group(1)
    expected = w * max(1,int(w/(16/9)))
    pixels = int(value(r"Completed pixels: (\d+)"))
    actual = int(value(r"Actual threads: (\d+)"))
    assert pixels == expected == int(value(r"Expected pixels: (\d+)"))
    assert actual == t, (actual,t)
    header = proc.stdout.split(None,4)[:4]
    assert header == [b"P3",str(w).encode(),str(expected//w).encode(),b"255"]
    return float(value(r"Render time: ([\d.eE+-]+)")),hashlib.sha256(proc.stdout).hexdigest(),actual,pixels
with open(a.output,"x",newline="") as f:
    writer=csv.writer(f)
    writer.writerow(["host","architecture","width","height","mode","schedule","requested_threads","actual_threads","repeat","seconds","pixels","sha256"])
    for w in a.widths:
        reference=None
        for mode,exe,t,s in [("serial",a.serial,1,"static")]+[("parallel",a.parallel,t,s) for s in a.schedules for t in a.threads]:
            for rep in range(1,a.repeats+1):
                seconds,digest,actual,pixels=run(exe,w,t,s)
                if reference is None: reference=digest
                if digest != reference: raise RuntimeError("Image mismatch at "+str((w,t,s,rep)))
                writer.writerow([platform.node(),platform.machine(),w,pixels//w,mode,s,t,actual,rep,seconds,pixels,digest])
                f.flush()
                print(w,mode,s,t,rep,seconds,flush=True)
