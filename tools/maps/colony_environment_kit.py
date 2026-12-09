#!/usr/bin/env python3
"""Original modular environment kit: standard OBJ/MTL, Z up, mm.
No disc assets or external dependencies. Export to ACR or inspect in Blender.
"""
import argparse
import collections
import hashlib
import json
import math
from pathlib import Path
import zipfile

PALETTE = {
    "concrete": (.68,.69,.71), "steel": (.19,.21,.23),
    "facade": (.21,.40,.63), "hazard": (.91,.76,.13),
    "oxidized": (.64,.31,.16), "signal": (.49,.25,.63),
    "moss": (.28,.43,.19), "team_a": (.2745,.7176,.2863),
    "team_b": (.9137,.1137,.1765),
}
class Scene:
    def __init__(self, title, width, depth):
        self.title, self.width, self.depth = title, width, depth
        self.verts, self.faces, self.modules = [], [], []
    def prism(self, name, polygon, bottom, top, material):
        """Closed convex polygon, CCW viewed from +Z; top may be sloped."""
        n = len(polygon)
        assert n >= 3 and material in PALETTE
        assert sum(polygon[i][0]*polygon[(i+1)%n][1]-polygon[(i+1)%n][0]*polygon[i][1] for i in range(n)) > 0
        heights = [top]*n if isinstance(top,(int,float)) else top
        assert len(heights)==n and all(h>bottom for h in heights)
        assert all(abs(x)<=self.width/2 and abs(y)<=self.depth/2 for x,y in polygon)
        offset = len(self.verts)+1
        self.verts.extend((x,y,bottom) for x,y in polygon)
        self.verts.extend((x,y,h) for (x,y),h in zip(polygon,heights))
        def face(a,b,c):
            self.faces.append((name,material,offset+a,offset+b,offset+c))
        for i in range(1,n-1):
            face(0,i+1,i)
            face(n,n+i,n+i+1)
        for i in range(n):
            j=(i+1)%n
            face(i,j,n+j)
            face(i,n+j,n+i)
        self.modules.append({"family":name,"material":material,"vertices":2*n,
            "triangles":4*n-4,"bounds":[min(x for x,y in polygon),min(y for x,y in polygon),bottom,
              max(x for x,y in polygon),max(y for x,y in polygon),max(heights)]})
    def box(self,name,x,y,w,d,b,t,mat):
        self.prism(name,[(x-w/2,y-d/2),(x+w/2,y-d/2),(x+w/2,y+d/2),(x-w/2,y+d/2)],b,t,mat)
    def cylinder(self,name,x,y,r,b,t,mat,sides=12):
        self.prism(name,[(x+r*math.cos(i*math.tau/sides),y+r*math.sin(i*math.tau/sides)) for i in range(sides)],b,t,mat)
    def ramp(self,x,y,w,d,high,reverse=False):
        h=[high,high,4.2,4.2] if reverse else [4.2,4.2,high,high]
        self.prism("access_ramp",[(x-w/2,y-d/2),(x+w/2,y-d/2),(x+w/2,y+d/2),(x-w/2,y+d/2)],4,h,"steel")
    def shell(self):
        w,d=self.width,self.depth
        self.box("foundation",0,0,w,d,0,4,"concrete")
        for sign in (-1,1):
            self.box("perimeter",sign*(w/2-2),0,4,d,4,42,"concrete")
            self.box("perimeter",0,sign*(d/2-2),w-8,4,4,42,"concrete")
            self.box("spawn",0,sign*(d/2-22),4,4,4,8,"team_a" if sign<0 else "team_b")
    def vessel(self,x,y):
        self.box("vessel_base",x,y,20,20,4,7,"steel")
        self.cylinder("pressure_vessel",x,y,8,7,33,"oxidized")
        for z in (12,23,31):
            self.cylinder("vessel_collar",x,y,8.5,z,z+1.4,"steel")
        self.cylinder("vent_stack",x,y,2.5,33,44,"steel",8)
    def barricade(self,x,y,w=18,d=5,h=12):
        self.box("blast_baffle",x,y,w,d,4,h,"concrete")
        self.box("warning_cap",x,y,w,d,h,h+1,"hazard")
    def gantry(self,x,y,w=32,d=6):
        for side in (-1,1):
            self.box("gantry_pier",x+side*(w/2-3),y,6,d,4,30,"steel")
        self.box("gantry_beam",x,y,w,d,30,34,"steel")
        self.box("gantry_signal",x,y,w-10,d,29,30,"signal")
    def platform(self,x,y,w,d,h):
        self.box("elevated_deck",x,y,w,d,h-2,h,"steel")
        for sx in (-1,1):
            for sy in (-1,1):
                self.box("deck_support",x+sx*(w/2-3),y+sy*(d/2-3),5,5,4,h-2,"concrete")
    def write(self,out):
        obj=["# Original colony environment", "mtllib env.mtl"]
        obj += [f"v {x:.5f} {y:.5f} {z:.5f}" for x,y,z in self.verts]
        last=None
        for family,mat,a,b,c in self.faces:
            if (family,mat)!=last:
                obj += [f"g {family}",f"usemtl {mat}"]
                last=(family,mat)
            obj.append(f"f {a} {b} {c}")
        data=("\n".join(obj)+"\n").encode()
        mtl="\n".join(f"newmtl {k}\nKd {r} {g} {b}\n" for k,(r,g,b) in PALETTE.items()).encode()
        with zipfile.ZipFile(out,"w",compression=zipfile.ZIP_DEFLATED) as z:
            for name,payload in (("environment.obj",data),("env.mtl",mtl)):
                info=zipfile.ZipInfo(name)
                info.compress_type=zipfile.ZIP_DEFLATED
                z.writestr(info,payload)
        manifest={"title":self.title,"source_units":"mm, z-up","width":self.width,"depth":self.depth,
          "module_count":len(self.modules),"triangles":len(self.faces),
          "families":dict(collections.Counter(m["family"] for m in self.modules)),
          "modules":self.modules,"archive_sha256":hashlib.sha256(out.read_bytes()).hexdigest()}
        out.with_suffix(".json").write_text(json.dumps(manifest,indent=2)+"\n")

def foundry():
    s=Scene("Ember Foundry",260,280);s.shell()
    for side in (-1,1):
        for y in (-58,0,58):s.vessel(side*76,y)
        for y in (-38,38):s.barricade(side*31,y,25,6,16)
        s.box("service_block",side*106,0,18,74,4,29,"facade")
    for y in (-84,84):s.gantry(0,y,48,8)
    # Crosswise cover creates an offset route rather than a single shooting lane.
    s.barricade(-13,0,36,8,20)
    s.barricade(22,15,22,6,13)
    return s

def switchyard():
    s=Scene("Crosswind Switchyard",280,260);s.shell()
    for x in (-49,49):
        s.platform(x,0,32,72,24)
        s.ramp(x,-56,24,40,24)
        s.ramp(x,56,24,40,24,True)
        for y in (-84,84):
            s.box("freight_stack",x,y,24,20,4,17,"oxidized")
    for y in (-30,30):s.gantry(0,y,40,6)
    for x,y in ((-95,-12),(95,12),(-12,0),(12,0)):
        s.barricade(x,y,12,12,13)
    return s

def relay():
    s=Scene("Obsidian Relay",260,260);s.shell()
    for x,y in ((-72,-50),(72,-50),(-72,50),(72,50)):
        s.cylinder("relay_foundation",x,y,16,4,10,"concrete",8)
        s.cylinder("relay_tower",x,y,8,10,47,"steel",8)
        s.cylinder("relay_crown",x,y,13,47,50,"signal",8)
        s.barricade(x,y+(-23 if y>0 else 23),22,5,14)
    # Open underside and two walkable ramps make the landmark a route, not a box.
    s.platform(0,0,38,40,22)
    s.ramp(0,-39,22,38,22)
    s.ramp(0,39,22,38,22,True)
    for x in (-38,38):
        s.box("utility_bank",x,0,12,26,4,16,"facade")
    return s

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("output",type=Path)
    args=p.parse_args();args.output.mkdir(parents=True,exist_ok=True)
    for key,make in (("ember-foundry",foundry),("crosswind-switchyard",switchyard),("obsidian-relay",relay)):
        s=make();s.write(args.output/(key+".zip"))
        print(key,len(s.modules),"modules",len(s.faces),"triangles")
if __name__=="__main__":main()
