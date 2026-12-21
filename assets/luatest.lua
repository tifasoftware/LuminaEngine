function onCall()
    luminaPic = lumina.loadTexture("lumina_dialog.png")
    entityPic = lumina.loadTexture("enph.png")
    entityName = "Christmas Present"

    lumina.say("Merry Christmas! Whatcha wanna do?", entityName, entityPic)
    answer = lumina.ask("Whatcha wanna do?", "Lumina", luminaPic, "What's inside?", "Fight X-mas Tree Mafia", "Drink hot cocoa")

    if answer == 1 then
        lumina.say("I don't know. How about you <b>open me</> to <i>find out.</>", entityName, entityPic)
    elseif answer == 2 then
        lumina.startBattle()
    elseif answer == 3 then
      lumina.MessageBox("You take a sip of hot chocolate.")
      lumina.say("<i>Mmmmmm!</> Delicious!", "Lumina", luminaPic)
    end

    lumina.unloadTexture(luminaPic)
    lumina.unloadTexture(entityPic)
end
