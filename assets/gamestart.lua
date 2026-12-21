function onCall()
  infiPic = lumina.loadTexture("infitechppc.png")
  infiName = "InfiTechPPC"

    lumina.MessageBox("Welcome to <c:#FF0099>Lumina Engine</>!")
    lumina.say("This is the <i>2026 Christmas Demo</>!", infiName, infiPic)
    lumina.say("Happy Holidays and a Happy <b>2027</b>", infiName, infiPic)

    lumina.unloadTexture(infiPic)
end
