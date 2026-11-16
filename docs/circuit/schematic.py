"""回路図を生成するスクリプト。

使い方:
    pip install schemdraw
    python docs/circuit/schematic.py

docs/circuit/schematic.svg と schematic.png を書き出す。
部品やピンを変えるときは、このファイルを編集して再実行する。
"""
from pathlib import Path

import schemdraw
import schemdraw.elements as elm
from schemdraw.util import Point

OUT = Path(__file__).resolve().parent
schemdraw.config(fontsize=11, bgcolor="white")


def net(d, name, at, side="right"):
    """配線の先に信号名（ネット名）を付ける。同じ名前どうしがつながっている意味。"""
    loc = "right" if side == "right" else "left"
    d += elm.Line().at(at).length(0.6).theta(0 if side == "right" else 180)
    d += elm.Label().label(name, loc=loc, fontsize=11, color="#1f4e79")


with schemdraw.Drawing(show=False) as d:
    # ---------- ESP32-DevKitC-32E ----------
    esp_pin_names = ["5V", "3V3", "GND", "GPIO4", "GPIO14", "GPIO27",
                     "GPIO21 (SDA)", "GPIO22 (SCL)", "GPIO16 (RX2)", "GPIO17 (TX2)"]
    nets = ["+5V", "+3V3", "GND", "IR_TX", "IR_RX", "PRESENCE",
            "SDA", "SCL", "LD_TX (opt)", "LD_RX (opt)"]
    n = len(esp_pin_names)
    esp = elm.Ic(pins=[elm.IcPin(name=p, side="right", slot=f"{n - i}/{n}", anchorname=f"p{i}")
                       for i, p in enumerate(esp_pin_names)],
                 size=(4.2, 8.0)).right().label("ESP32-DevKitC-32E", loc="top", fontsize=13)
    d += esp.at((0, 0)).anchor("p0")
    for i, name in enumerate(nets):
        net(d, name, getattr(esp, f"p{i}"))
    d += elm.Label().at(esp.p9 + Point((-4.4, -1.3))).label(
        "Power: USB 5V. Strapping pins 0/2/12/15 and flash pins 6-11 are not used.",
        loc="right", fontsize=9, color="#666666")

    # ---------- IR transmitter ----------
    tx0 = (12.5, 1.5)
    d += elm.Label().at((tx0[0] - 3.0, tx0[1] + 1.0)).label("IR transmitter", loc="right", fontsize=13)
    d += (vcc := elm.Vdd().at(tx0).label("+5V"))
    d += elm.Resistor().down().label("R1 47Ω", loc="bottom", fontsize=10)
    d += elm.LED().down().label("D1 IR LED\nOSI5LA5A33A-B", loc="bottom", fontsize=10)
    d += (q1 := elm.BjtNpn(circle=True).right().anchor("collector").label("Q1\n2SC2120-Y", loc="right", fontsize=10))
    d += elm.Line().at(q1.emitter).down().length(0.4)
    d += elm.Ground()
    d += elm.Line().at(q1.base).left().length(0.4)
    d += elm.Resistor().left().label("R2 1kΩ", loc="top", fontsize=10)
    d += elm.Label().label("IR_TX", loc="left", fontsize=11, color="#1f4e79")
    d += elm.Line().at(vcc.start).right().length(3.0)
    d += elm.Capacitor(polar=True).down().label("C1 100µF", loc="bottom", fontsize=10)
    d += elm.Ground()

    # ---------- IR receiver ----------
    rx = elm.Ic(pins=[elm.IcPin(name="OUT", pin="1", side="left", slot="3/3"),
                      elm.IcPin(name="GND", pin="2", side="left", slot="2/3"),
                      elm.IcPin(name="VCC", pin="3", side="left", slot="1/3")],
                size=(2.6, 2.4)).right().label("OSRB38C9AA", loc="top", fontsize=11)
    d += rx.at((13.0, -9.5)).anchor("OUT")
    d += elm.Label().at(rx.OUT + Point((-1.6, 1.4))).label("IR receiver", loc="right", fontsize=13)
    net(d, "IR_RX", rx.OUT, side="left")
    net(d, "GND", rx.GND, side="left")
    net(d, "+3V3", rx.VCC, side="left")

    # ---------- LD2410C ----------
    ld = elm.Ic(pins=[elm.IcPin(name=p, side="left", slot=f"{5 - i}/5") for i, p in enumerate(["VCC", "GND", "OUT", "TX", "RX"])],
                size=(2.8, 4.0)).right().label("HLK-LD2410C", loc="top", fontsize=11)
    d += ld.at((22.0, 1.5)).anchor("VCC")
    d += elm.Label().at(ld.VCC + Point((-2.2, 1.4))).label("Presence sensor", loc="right", fontsize=13)
    for p, nn in [("VCC", "+5V"), ("GND", "GND"), ("OUT", "PRESENCE"), ("TX", "LD_TX (opt)"), ("RX", "LD_RX (opt)")]:
        net(d, nn, getattr(ld, p), side="left")
    d += elm.Label().at(ld.RX + Point((-2.2, -1.0))).label("Supply 5V / logic 3.3V\nTX, RX: only when UART is used", loc="right", fontsize=9, color="#666666")

    # ---------- BH1750 ----------
    bh = elm.Ic(pins=[elm.IcPin(name=p, side="left", slot=f"{5 - i}/5") for i, p in enumerate(["VCC", "GND", "SDA", "SCL", "ADO"])],
                size=(2.8, 4.0)).right().label("BH1750FVI (GY-30)", loc="top", fontsize=11)
    d += bh.at((22.0, -8.5)).anchor("VCC")
    d += elm.Label().at(bh.VCC + Point((-2.2, 1.4))).label("Light sensor", loc="right", fontsize=13)
    for p, nn in [("VCC", "+3V3"), ("GND", "GND"), ("SDA", "SDA"), ("SCL", "SCL")]:
        net(d, nn, getattr(bh, p), side="left")
    d += elm.Line().at(bh.ADO).left().length(0.6)
    d += elm.Label().label("NC (I2C addr 0x23)", loc="left", fontsize=10, color="#666666")

    d.save(str(OUT / "schematic.svg"))
    d.save(str(OUT / "schematic.png"), dpi=150)
print("saved")
