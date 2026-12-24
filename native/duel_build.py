"""Bind the EUR card and duel routines to one typed native duel state."""
from pathlib import Path


def function(address):
    name="func_"+address
    folder="overlay002" if address.startswith("ov002") else "main"
    source=Path("../src",folder,name+".c").read_text()
    start=source.index(" "+name+"(")
    return source[source.rfind("\n",0,start)+1:]


def duel(address):
    return function("ov002_0"+address)


with open("build/engine.inc","w") as out:
    out.write(duel("21b009c").replace("(data_ov002_022d016c + 3300)", "&duel.randomSeed"))
    out.write(duel("21b00d0"))
    for address in ("21ba230","21ba38c"):
        body=duel(address).replace("data_ov002_022cf17c","((char *)&duel+16)")
        body=body.replace("data_ov002_022cf16c","((char *)&duel)")
        out.write(body)
    body=duel("21c3754").replace("struct Rec3754","Ov002CardWord")
    body=body.replace("data_ov002_022cf178","((char *)&duel+12)")
    body=body.replace("data_ov002_022cf16c","((char *)&duel)")
    body=body.replace("func_ov002_021ba1e8(arg1->flag13, (int)arg1);",
                      "return extra_card(arg1->player, *arg1);")
    out.write(body)
    out.write(duel("21ba4ec").replace("021c3754(arg0, &local)","021c3754(arg0, (Ov002CardWord *)&local)"))
    body=duel("21ae89c").replace("data_ov002_022cd73c.f0","initial_seed")
    body=body.replace("data_ov002_022cd73c.f10","first_player")
    body=body.replace("data_ov002_022cd750","&decks[0]").replace("data_ov002_022cd858","&decks[1]")
    # Offline controller configuration. Keep the two opening draw requests.
    body=body.replace("data_ov002_022cd73c.f8","controllers[0]").replace("data_ov002_022cd744","controllers")
    body=body.replace("func_ov002_021b085c(0);","return 0;")
    out.write(body)
    out.write(duel("21b0b54").replace("data_ov002_022cd31c[","((int *)data_ov002_022cd31c)[").replace("data_ov002_022cd3f0","((u32 *)(data_ov002_022cd31c+0xd4))"))
    out.write(duel("21d109c").replace("data_ov002_022d016c.fcec","duel.turnPlayer")
              .replace("data_ov002_022d016c.fcf0","duel.turnCount")
              .replace("data_ov002_022d016c.fd1c","duel.turnStep")
              .replace("data_ov002_022d016c.fd20","duel.stepState")
              .replace("data_ov002_022d016c.fcf8","duel.phase")
              .replace("data_ov002_022cd73c.f4","0")
              .replace("data_ov002_022ce950[0]","queue.f0")
              .replace("data_ov002_022cf16c","((char *)&duel)"))
    out.write(duel("21d05a4").replace("data_ov002_022ce950.","queue.")
              .replace("data_ov002_022cf17c","((char *)&duel+16)")
              .replace("data_ov002_022cf18c","((char *)&duel+32)")
              .replace("data_ov002_022cf178","((char *)&duel+12)")
              .replace("data_ov002_022cf16c","((char *)&duel)")
              .replace("data_ov002_022cf168","queue.card").replace("(&queue.card,","((int *)&queue.card,")
              .replace("data_ov002_022d016c[0x33e]","duel.phase")
              .replace("data_ov002_022d016c[0x34]","duel.flags")
              .replace("data_ov002_022d016c","((u32 *)((char *)&duel+0x1000))")
              .replace("queue.card.pos","queue.card.index").replace("queue.card.side","queue.card.player"))
    body=duel("21d4f18")
    body=body.replace("data_ov002_022ce950","queue").replace("data_ov002_022ce958","queue.entries")
    body=body.replace("func_ov002_0229cd70((int)&queue, (int)queue.entries, 8);","memcpy(&queue,queue.entries,8);")
    body=body.replace("func_ov002_0229cd70((int)&queue.entries[i], (int)&queue.entries[i+1], 8);","queue.entries[i]=queue.entries[i+1];")
    body=body.replace("data_ov002_022cd968.flags.","flags.").replace("data_ov002_022cd73c.mode","controllers[0]")
    body=body.replace("func_ov002_021b085c(0);","return -1;").replace("func_ov002_021d4e10()","-1")
    body=body.replace("func_ov002_021b1570(7, -1, &queue, 8);","return -1;")
    out.write(body.replace("commandState++;","commandState++; /* fall through */"))
    out.write(duel("21b025c").replace("void *self","int self"))
    out.write(duel("21b0388").replace("void *self","int self").replace(">= data_ov002_022cf16c.timeUpTurn",">= (u32)data_ov002_022cf16c.timeUpTurn"))
    out.write(duel("21b04c8").replace("data_ov002_022cd73c.b","0").replace("data_ov002_022cd744","controllers"))
