#include "story.h"
#include <map>

std::vector<Line> prologueHome() {
    return {
        {"", "The orchard below the border keep. The last warm evening of the year."},
        {"Mira", "That's the branch, you know. The very one."},
        {"Rowan", "We agreed never to talk about the branch."},
        {"Mira", "You agreed. I was laughing too hard."},
        {"Garrick", "My lord. Your father wants the gate counted, the grain counted, and you at supper with clean hands. In that order."},
        {"Rowan", "Does he ever want anything just because it's nice?"},
        {"Garrick", "He said to let you stay out another hour. I wasn't to tell you it was him."},
        {"", "It is a good hour. Rowan will spend a long time trying to remember all of it."},
    };
}

std::vector<Line> prologueCamp() {
    return {
        {"", "That night Lord Vargus came with fire. By morning the keep was his, and Rowan's father was dead."},
        {"", "Nine days later. A cold camp in the hills. Eight people, and one cooking pot."},
        {"Nia", "Hold still, my lord. It's only a small stitch."},
        {"Rowan", "They've all got somewhere else they could be, Nia. I should tell them to go."},
        {"Pell", "I looked, this morning. I flew right to the border. It's just more road, with nobody on it that I like."},
        {"Tobin", "I'd leave, but Elsa's set fire to my boots."},
        {"Elsa", "I was drying them! I'm getting much better. That's only one boot."},
        {"Sable", "I was robbing your keep the night it fell. I got out with six spoons. I've felt odd about it ever since, so here. Five spoons."},
        {"Rowan", "I'm not him, Garrick. I've got his sword, and that's all I've got."},
        {"Garrick", "Thirty years I stood where your father told me to. Never once because he had a sword."},
        {"Mira", "And you've got seven of us and a pot. And five spoons."},
        {"Rowan", "...Then in the morning, we go home."},
    };
}

std::vector<CampScene> campScenes(int chapter) {
    switch (chapter) {
        case 0: return {
            {{}, {
                {"", "That night, in the yard of the border keep."},
                {"Rowan", "Vargus called it a needle. My father's rapier."},
                {"Nia", "Well, it is one. Look at it."},
                {"Rowan", "You're meant to be the kind one."},
                {"Nia", "My mother had a dozen needles, my lord. She never won a battle with them. But half the village was held together by her stitches."},
                {"Rowan", "...I'll try to remember that when someone swings an axe at me."},
            }},
            {{"Rin"}, {
                {"Tobin", "That's your fourth bowl."},
                {"Rin", "Fifth. You were not looking."},
                {"Tobin", "Where does it GO?"},
                {"Rin", "Into the sword arm. Pass the bread."},
            }},
        };
        case 1: return {
            {{}, {
                {"", "The army camps among the chimneys of Ashgate."},
                {"Garrick", "I was here once, with your father. There was a fair. He lost a week's pay at the ring toss."},
                {"Rowan", "He never told me that."},
                {"Garrick", "He told me not to tell you. He said a boy ought to think his father can throw."},
                {"Rowan", "...What else did he say not to tell me?"},
                {"Garrick", "Get some sleep, my lord."},
            }},
            {{"Hale"}, {
                {"Hale", "Let's see. One turncoat fee, one boss flanked, half a boot. I'm keeping a ledger, you know."},
                {"Sable", "I know. I read it. You put me down as 'thief, suspicious'."},
                {"Hale", "That was in my inside pocket!"},
                {"Sable", "Under 'suspicious', yes."},
            }},
        };
        case 2: return {
            {{}, {
                {"", "Snow on the high pass. One fire, and everyone too close to it."},
                {"Quill", "Eleven, by my count."},
                {"Tobin", "Nine. Two of yours were already falling over."},
                {"Quill", "Because of the arrow."},
                {"Tobin", "Because of the CLIFF."},
                {"Elsa", "Is the ground warm to anyone else? We're on a mountain top. In the snow."},
                {"Rowan", "...Sleep with your boots on, everyone."},
            }},
            {{"Wren"}, {
                {"Wren", "You left half your rations at the clan shrine."},
                {"Pell", "They're hungry. We're only cold."},
                {"Wren", "Lowlanders take from this mountain. They don't leave things on it."},
                {"Pell", "Maybe that's why it's in such a mood."},
            }},
        };
        case 3: return {
            {{}, {
                {"", "By the river Drown, after the rain."},
                {"Rowan", "Ysolde could have run. She had a horse and an open road."},
                {"Mira", "She'd given her word. She was the best rider I ever saw, and she gave it to a crown instead of a person."},
                {"Rowan", "Who did you give yours to?"},
                {"Mira", "To you, stupid. In the orchard. You were nine, and you'd fallen out of the tree."},
            }},
            {{"Kael"}, {
                {"Kael", "Second place, three years running. Do you know what that does to a man, Mira?"},
                {"Mira", "Improves his character?"},
                {"Kael", "I practiced your turn every night for a year. The left-hand one."},
                {"Mira", "Kael. I only turn left because I can't turn right."},
                {"Kael", "...I'm going to go and lie down in the river."},
            }},
            {{"Bram"}, {
                {"Lyra", "You've carved something. Is it a bear?"},
                {"Bram", "It's my wife."},
                {"Lyra", "Oh! Oh, she's... very strong."},
                {"Bram", "She is that. Mill's still standing. She was holding the door shut with the anvil when I got there."},
            }},
        };
        case 4: return {
            {{}, {
                {"", "Millbrook's granary burned till morning. The people did not."},
                {"Garrick", "Eight turns, my lord. As promised."},
                {"Rowan", "You were on one knee by the sixth."},
                {"Garrick", "A knee's still a wall, if you put a shield on it."},
                {"Rowan", "Why did they burn the grain? He wants to rule here. What's a king of ashes going to eat?"},
                {"Garrick", "I've been asking myself that all night. I don't care for any of the answers."},
            }},
            {{"Ozric"}, {
                {"Elsa", "You had students. How many?"},
                {"Ozric", "Three. Two were dreadful. One was better than me, and knew it, which was worse."},
                {"Elsa", "What were they like?"},
                {"Ozric", "Late. Always late. I still set out the chairs. ...Your fire is lopsided, girl. Come here, I'll show you."},
            }},
        };
        case 5: return {
            {{}, {
                {"", "Dry ground at last. The marsh lights go out one by one behind them."},
                {"Nia", "Morwen said every soul feeds the crown. Feeds it. Like a stove."},
                {"Ash", "Falcon Wing stories say the first king lit it from the mountain. That it's never once gone out."},
                {"Rowan", "What happens to a fire nobody feeds?"},
                {"Nia", "It goes out, I suppose. Or it goes looking."},
            }},
            {{"Orin"}, {
                {"Elsa", "That's an E. Like the start of my name."},
                {"Orin", "And this one's an O. It's the only one I knew. Morwen said I didn't need the rest."},
                {"Elsa", "What would you write, if you had them all?"},
                {"Orin", "...'Orin was here.' Somewhere people could see it."},
            }},
        };
        case 6: return {
            {{}, {
                {"", "Under the broken wall, with the castle's one lit window above them."},
                {"Rowan", "'A boy with a needle.' Dorne said it too. I think they're handing it out with the armor."},
                {"Sable", "Want my advice? I've robbed a lot of big men. They're only ever looking at your hands."},
                {"Rowan", "And what should they be looking at?"},
                {"Sable", "Who's standing behind them. ...That's it. That's my entire career."},
            }},
            {{"Dain"}, {
                {"Garrick", "Your lord's in those dungeons. You'll want to go in first."},
                {"Dain", "I held a gate for the man who put him there. I've no right to go in at all."},
                {"Garrick", "I left my lord in a burning keep, champion. Because he told me to. You still go in. Take it from one who couldn't."},
                {"Dain", "...Does the boy know?"},
                {"Garrick", "No."},
            }},
        };
        case 7: return {
            {{}, {
                {"", "No one celebrates. In the throne room, on an empty chair, the crown is still burning."},
                {"Elsa", "I've tried water, sand and a rather rude word. It won't go out."},
                {"Garrick", "Then we bury it."},
                {"Nia", "Listen. Put your ear to the floor. Something down there is... breathing."},
                {"Rowan", "Malrec said he was feeding it. All that burning wasn't the war. It was the wage."},
                {"Sable", "On the brighter side, his armory was unlocked. Well. It is now. New steel for everyone!"},
            }},
            {{"Sera"}, {
                {"Sera", "The upper cells are empty. The guards say everyone was moved below. A week ago."},
                {"Pell", "Then below is where we're going. Take my spare saddle strap, yours is about to go."},
                {"Sera", "You'd fly in a cellar? For people you never met?"},
                {"Pell", "I'd complain about the ceiling. But yes."},
            }},
        };
        case 8: return {
            {{}, {
                {"", "Deep under the castle, they bar a door and light a small, careful fire."},
                {"Aldric", "Two years in the dark, and you learn its sounds. There's a road under here. Old as the crown. It runs to the mountain."},
                {"Rowan", "To Ember Peak. Where the ground was warm."},
                {"Aldric", "You have your father's frown, you know. He came to my hall once, to ask for grain. For a village that wasn't even his."},
                {"Rowan", "Did you give it to him?"},
                {"Aldric", "I gave him half. He looked at me with that frown until I gave him the rest."},
            }},
            {{"Dain"}, {
                {"Dain", "My lord. I held their gate. I fought the people who came to free you."},
                {"Aldric", "I heard. The jailers were very proud of it."},
                {"Dain", "I'll give you back my sword."},
                {"Aldric", "Dain. I counted the days in there by your letters to my daughter. You wrote every week, and never once said you were afraid. Keep the sword. Next time, say so."},
            }},
            {{"Sera"}, {
                {"Sera", "They were in the last cell. My mother asked if I'd been eating."},
                {"Ash", "Two years in a dungeon, and that's what she asked?"},
                {"Sera", "I said no. She hit me with a spoon. Where did she get a SPOON?"},
                {"Pell", "Are you crying?"},
                {"Sera", "It's a very smoky fire."},
            }},
            {{"Jory"}, {
                {"Jory", "I had the keys the whole time. Eleven months. I'd stand by the doors at night and just... hold them."},
                {"Sable", "I've opened four hundred locks. Never once did anybody say thank you."},
                {"Jory", "Is that supposed to help?"},
                {"Sable", "Forty people said it to you today, turnkey. You're ahead of me."},
            }},
        };
        case 9: return {
            {{}, {
                {"", "The tunnels climb. The air tastes of iron. Nobody wants to sleep first."},
                {"Garrick", "My lord. The night the keep fell. I told you your father was dead when I found you."},
                {"Rowan", "I remember."},
                {"Garrick", "He wasn't. He was holding the stair. He put you in my arms and said, 'Hold this line instead.' And I walked away from him."},
                {"Rowan", "...You've carried that all this way? In that armor?"},
                {"Garrick", "I'd have told you sooner. I couldn't find a place to set it down."},
                {"Rowan", "Here's fine, Garrick. Set it down here."},
            }},
            {{"Grub", "Rin"}, {
                {"Grub", "Sword lady. Is soup for everyone? Or is soup for some?"},
                {"Rin", "Soup is for whoever sits down."},
                {"Grub", "...Grub is sitting."},
                {"Rin", "Then hold out your bowl."},
                {"Grub", "Grub does not have bowl."},
                {"Rin", "Take mine. I have not said that to anyone before. Eat before I think about it."},
            }},
            {{"Grub"}, {
                {"Tobin", "So is 'Grub' short for something?"},
                {"Grub", "Yes. Is short for 'Hey, Grub.'"},
                {"Lyra", "You could pick a new name, if you like. A grander one."},
                {"Grub", "Hmm. Grub thinks. Grub picks... 'Sir Grub.'"},
                {"Tobin", "Can he do that?"},
                {"Rowan", "I don't see who's going to stop him. Good night, Sir Grub."},
            }},
            {{"Tavik"}, {
                {"Garrick", "You were the last one standing in their pit. How long?"},
                {"Tavik", "Two hundred and six fights."},
                {"Garrick", "What kept you going?"},
                {"Tavik", "There was a small goblin who snuck me bread. I wished to see what he would do next."},
            }},
            {{"Hale"}, {
                {"Hale", "Working out what you owe me, my lord. Danger pay, dungeon pay, mushroom pay..."},
                {"Rowan", "And what does it come to?"},
                {"Hale", "Funny thing. I got to the bottom of the page and it says I owe you. Must have dropped a number somewhere."},
            }},
        };
        case 10: return {
            {{}, {
                {"", "On the doorstep of the dark. They light a fire, though no one here is cold."},
                {"Sylvi", "I was a girl when Aurex went in there. He was not wicked. There was a winter that wouldn't end, so he made a bargain with something warm."},
                {"Rowan", "And the crown was the price?"},
                {"Sylvi", "The crown was the leash. It took us two hundred years to ask who was holding the other end."},
            }},
            {{"Ozric", "Vesper"}, {
                {"Vesper", "You got old."},
                {"Ozric", "You got tall. You're also three years late for your lesson."},
                {"Vesper", "I burned people, Master. For her. I was very good at it."},
                {"Ozric", "...I kept your chair. I set it out every morning. Do you know how foolish a man looks, teaching a chair?"},
                {"Vesper", "What was today's lesson?"},
                {"Ozric", "How to put a fire out. Sit down, child. We'll start at the beginning."},
            }},
            {{"Vesper", "Orin"}, {
                {"Orin", "You were hers too. Not Morwen's, but... someone's."},
                {"Vesper", "How did you stop?"},
                {"Orin", "Somebody asked me what I wanted. I didn't have an answer. I still followed him, in case he asked again."},
            }},
        };
        case 11: return {
            {{}, {
                {"", "Two moons. No wind. The fire burns straight up, and very blue."},
                {"Nia", "So it isn't wicked either. It was small, and lost, and it was cold. And a king picked it up."},
                {"Rowan", "And neither of them ever let go."},
                {"Nia", "People don't. That's most of what I treat."},
                {"Rowan", "...How do you make somebody let go of something, Nia?"},
                {"Nia", "Mostly? You sit with them until they notice they're holding it."},
            }},
            {{"Blink"}, {
                {"Pell", "Does it... land?"},
                {"Blink", "..."},
                {"Pell", "Does it eat?"},
                {"Blink", "...!"},
                {"Pell", "That was my saddle strap. That was my SPARE saddle strap."},
            }},
            {{"Blink", "Grub"}, {
                {"Grub", "Blink says you have nice faces. Very small eyes. Blink is sorry for you."},
                {"Sable", "You can UNDERSTAND it?"},
                {"Grub", "No. Grub is guessing. But look how it blinks!"},
                {"Blink", "...!!"},
            }},
            {{"Kael"}, {
                {"Kael", "If we don't come out of there, I want you to know I let you win. All three years."},
                {"Mira", "You absolutely did not."},
                {"Kael", "No. But I wanted to see your face when I said it."},
                {"Mira", "Come out of there, Kael. I'll race you. I'll even turn right."},
            }},
            {{}, {
                {"", "Later. One moon has set. Nobody is asleep."},
                {"Tobin", "I baked before all this. Did anyone know that? My gran's shop. I burned every loaf for a month."},
                {"Pell", "What'll you do after?"},
                {"Tobin", "Burn some more. ...After. That's a good word. After."},
                {"Garrick", "My lord. Tomorrow. What are your orders?"},
                {"Rowan", "Same as the first day, Garrick. Hold the line."},
                {"Garrick", "...And you?"},
                {"Rowan", "I'll go and see about some mending."},
            }},
        };
        case 13: return {  // the King's Drains
            {{}, {
                {"", "Behind the inner gate, in a wash-house. There is a queue for the only bucket."},
                {"Rowan", "I had a speech ready for Malrec. It was quite good. I can't give it smelling like this."},
                {"Garrick", "Your father had a speech, before Ashgate. He dropped it in a horse trough."},
                {"Rowan", "What did he say instead?"},
                {"Garrick", "'Well, come on, then.' I'd have followed him off a cliff."},
            }},
            {{}, {
                {"Sable", "That cat's still following us. It came out of the slime, and it's picked Elsa."},
                {"Elsa", "I'm calling him Glorp."},
                {"Tobin", "You can't call him Glorp."},
                {"Elsa", "He answers to it. He doesn't answer to 'Tobin', I tried."},
            }},
        };
        case 14: return {  // the Weeping Mire
            {{}, {
                {"", "They sleep the day through, and wake at dusk. With nobody walking about in it, the mire is only a sad, quiet, rather pretty place."},
                {"Nia", "I've been reading the names. Someone's kept every one of them clean."},
                {"Rowan", "All those years, and nobody ever told him he could stop."},
                {"Nia", "Who tells you, my lord?"},
                {"Rowan", "...You do. Mostly by hiding my boots."},
            }},
            {{"Maren"}, {
                {"Elsa", "How do you keep it so steady? Mine always wants to be bigger."},
                {"Maren", "I don't tell it to burn. I tell it somebody's coming."},
                {"Elsa", "...Could you show me?"},
                {"Maren", "Hold it low. Lower. There. Now think of someone who's late for supper."},
            }},
            {{"Maren", "Jory"}, {
                {"Jory", "There were forty in the cells. I used to say their names at night, so somebody had."},
                {"Maren", "There were eleven in the cart. I do that too."},
                {"Jory", "Would you... want to do them together? I'll go first."},
            }},
        };
        case 15: return {  // the Peaks of Long Winter
            {{}, {
                {"", "Under the summit. Everything is dripping. Nobody minds."},
                {"Quill", "That's crocuses. On the north face. I've walked this ridge thirty years and I never saw ground here."},
                {"Rowan", "She'd just been waiting for somebody to say she was finished."},
                {"Mira", "You do that, you know. You walk up to frightening things and ask if they're all right."},
                {"Rowan", "It's worked so far."},
                {"Mira", "It worked on me. I was a terrifying ten-year-old."},
            }},
            {{"Tavik", "Grub"}, {
                {"Grub", "Tavik! Grub has made Tavik from snow!"},
                {"Tavik", "It has no neck."},
                {"Grub", "Yes. Is very like."},
                {"Tavik", "...It is. May I make one of you? I will need only a small amount of snow."},
            }},
            {{"Hale"}, {
                {"Hale", "Cold-weather supplement. Slipping-over supplement. That's in the contract, look."},
                {"Garrick", "I fell over eleven times, sellsword. How much is that worth?"},
                {"Hale", "To me? Watching? I should be paying you."},
            }},
        };
        case 16: return {  // the Caldera
            {{}, {
                {"", "The far side of the crater. Behind them, a deep and contented snore shakes the stones."},
                {"Tobin", "We fought a dragon. I'm going to tell my grandchildren that we fought a dragon."},
                {"Pell", "She yawned in the middle, Tobin."},
                {"Tobin", "I'm going to tell them MOST of it."},
                {"Garrick", "It's close now, my lord. Whatever's under this. I can feel it through my boots."},
                {"Rowan", "She called it whimpering. Not roaring. I keep thinking about that."},
            }},
            {{"Maren"}, {
                {"Maren", "It's crying. The thing down there. I know what that sounds like, from a long way off in the dark."},
                {"Rowan", "What did you do, when you heard it?"},
                {"Maren", "I went and got them."},
            }},
        };
        default: return {};
    }
}

std::vector<Line> rivalTalk(const std::string& a, const std::string& b) {
    using Pair = std::pair<std::string, std::string>;
    static const std::map<Pair, std::vector<Line>> talks = {
        {{"Garrick", "Brannoc"}, {{"Brannoc", "Garrick! I taught you to hold that shield."},
                                  {"Garrick", "You taught me what it was for. You're the one who forgot."}}},
        {{"Mira", "Ysolde"}, {{"Ysolde", "Mira. You always rode better than you obeyed."},
                              {"Mira", "You taught me both. I only kept the useful one."}}},
        {{"Kael", "Ysolde"}, {{"Kael", "Captain. Please. Put it down."},
                              {"Ysolde", "Keep your lance up, Kael. I taught you better than that."}}},
        {{"Maren", "Hollin"}, {{"Hollin", "Little Maren. I dug yours by the willow. I never had the heart to fill it in."},
                              {"Maren", "I know, Mister Hollin. Thank you for the flowers."}}},
        {{"Orin", "Morwen"}, {{"Morwen", "My little lost thing. Come here."},
                              {"Orin", "My name is Orin. You never once used it."}}},
        {{"Dain", "Dorne"}, {{"Dorne", "You, Dain? Of all of them?"},
                             {"Dain", "You held the wall for thirty years, old man. Did you ever look at what was behind it?"}}},
        {{"Sera", "Malrec"}, {{"Malrec", "I still hold your family's chains, little wing."},
                              {"Sera", "Then you'd better hold them tight."}}},
        {{"Elsa", "Malrec"}, {{"Malrec", "A hedge mage. How quaint. Do you know what real fire is?"},
                              {"Elsa", "It's what my gran cooked dinner on. You people make everything so grim."}}},
        {{"Sable", "Voss"}, {{"Voss", "I know you. You broke OUT of here. Twice."},
                             {"Sable", "Three times. You never noticed the second."}}},
        {{"Jory", "Voss"}, {{"Voss", "Turnkey! Give me those keys!"},
                            {"Jory", "No, sir. I don't think I will, sir."}}},
        {{"Aldric", "Voss"}, {{"Aldric", "Two years you've counted out my bread, Voss."},
                              {"Voss", "And I'd shorted you every day, my lord."}}},
        {{"Grub", "Skrag"}, {{"Skrag", "GRUB? Grub is nothing! Grub is BAIT!"},
                             {"Grub", "Is SIR Grub now. Sir Grub has soup friends."}}},
        {{"Tavik", "Skrag"}, {{"Skrag", "Pit-man! Two hundred fights I fed you!"},
                              {"Tavik", "Two hundred and six. This is the last one."}}},
        {{"Vesper", "Veyra"}, {{"Veyra", "Vesper, my brightest candle. Come home."},
                               {"Vesper", "You never wanted a student. You wanted a match."}}},
        {{"Ozric", "Veyra"}, {{"Veyra", "The schoolmaster. She cried for you, at first."},
                              {"Ozric", "I have been polite for sixty years, madam. That is now over."}}},
        {{"Sylvi", "Veyra"}, {{"Veyra", "Still guarding the door, Sylvi? After what he did to us both?"},
                              {"Sylvi", "You were my friend before you were his queen. I'll be quick."}}},
        {{"Blink", "Ommat"}, {{"Ommat", "LITTLE ONE. YOU WOULD GO WITH THEM? THEY ARE SO BRIEF."},
                              {"Blink", "...!"}}},
        {{"Grub", "Ommat"}, {{"Ommat", "WHAT IS THIS."}, {"Grub", "Is Sir Grub! What is YOU? Is just eye! Where is rest of you?!"}}},
        {{"Tobin", "Ommat"}, {{"Tobin", "I just want to say, for a target, you are very, very considerate."}}},
        {{"Blink", "Cindermaw"}, {{"Blink", "...?"}, {"", "For a moment, the great worm turns its head, as if it knew that voice."}}},
        {{"Sylvi", "Aurex"}, {{"Aurex", "Sylvi? ...Is it spring yet?"},
                              {"Sylvi", "It has been spring two hundred times, my king. You can rest now."}}},
        {{"Garrick", "Aurex"}, {{"Aurex", "A shield. I had shields once. They all burned."},
                                {"Garrick", "Mine's been burned before, Majesty. It's still here. So am I."}}},
        {{"Mira", "Aurex"}, {{"Aurex", "Swear yourself to me, rider. I will keep you warm forever."},
                             {"Mira", "I'm already sworn. To a boy in an orchard."}}},
        {{"Grub", "Aurex"}, {{"Aurex", "What... are you?"},
                             {"Grub", "Is a knight. You is a king with no pants on fire. Wait. Grub will start again."}}},
        {{"Nia", "Cindermaw"}, {{"Nia", "It isn't hungry. It's only never been told 'enough'."}}},
        {{"Garrick", "Cindermaw"}, {{"Garrick", "HOLD THE LINE!"}}},
        {{"Tobin", "Cindermaw"}, {{"Tobin", "I have burned bread hotter than you!"}, {"Quill", "That doesn't even make sense!"}}},
    };
    auto it = talks.find({a, b});
    if (it == talks.end()) it = talks.find({b, a});
    return it == talks.end() ? std::vector<Line>{} : it->second;
}

std::vector<Line> crownTalk() {
    return {
        {"", "The great worm falls, and does not rise. Where it lay there is only a small iron ring, and a small blue flame."},
        {"Nia", "Is it over?"},
        {"", "Then the crown speaks. It uses the voice of Rowan's father."},
        {"The Crown", "Rowan. You came all this way. You must be so cold."},
        {"Rowan", "...That isn't fair."},
        {"The Crown", "Put me on. No more winters. No more burned towns. You would be a GOOD king. They all said so, you know. Every one of them."},
        {"The Crown", "What else could you possibly do? You're only a boy with a needle."},
        {"", "The flame leans toward his hand."},
    };
}

std::vector<Line> crownTaken() {
    return {
        {"", "It is warm. It is so very warm."},
        {"", "King Rowan the Kind ends the famine that spring. There are songs about it."},
        {"", "In the fifth year a hard frost comes, and the crown asks him for one empty barn. It is only a barn."},
        {"", "In the ninth year it asks for a village."},
        {"Garrick", "My lord. There are people in there."},
        {"King Rowan", "Hold the line, Garrick."},
        {"", "...And the boy at the gate, with a sword too big for him, looks up at the king and asks him WHY."},
        {"Rowan", "...No."},
        {"Rowan", "No. That's how you did it. That's how you did it to every single one of them."},
        {"", "The flame flinches. His hand is still open. It has not touched the crown. Not yet."},
    };
}

std::vector<Line> crownBroken() {
    return {
        {"Rowan", "You're right. It is only a needle."},
        {"Rowan", "My healer told me something, the first night of all this. She said they're no good for winning battles."},
        {"Rowan", "They're for mending."},
        {"", "He sets the point of the rapier in the one old crack, where a tired king once tried to take it off. And he leans."},
        {"", "It makes a very small sound."},
        {"Rowan", "There. Go to sleep. It's all right. You can go to sleep now."},
        {"", "All through the mountain, all through the March, the fire goes out. And for the first time in two hundred years, the dead lie down."},
        {"Nia", "Rowan. Your hands. Give them here."},
        {"Rowan", "The blade's broken."},
        {"Garrick", "It did its job, my lord."},
        {"Rowan", "Garrick... I can't feel the heat any more. Is it cold in here? It's freezing."},
        {"Garrick", "Aye. It's winter, lad. It's just winter."},
        {"Grub", "Grub has blanket."},
    };
}

std::vector<Line> homecoming() {
    return {
        {"", "They come down off the mountain at sunrise, in the snow, all of them talking at once."},
        {"Mira", "They'll want to crown you, you know. By suppertime."},
        {"Rowan", "Then I'll be late for supper."},
        {"Aldric", "Somebody must rule the March, boy."},
        {"Rowan", "Must they? Garrick held a town. Nia stitched it back together. I just kept asking people to come along."},
        {"Rowan", "We'll have a table. A long one. Anyone who carried something gets a chair."},
        {"Hale", "Do the chairs pay?"},
        {"Sable", "They'll notice if the silver goes missing. I mean, I'd notice."},
        {"", "And so there was never another king in the Ember March. There was a table, and it was very loud, and it lasted."},
        {"", "This is what became of them."},
    };
}

std::vector<Line> lastWords(bool rin) {
    std::string eater = rin ? "Rin" : "Tobin", shout = rin ? "RIN" : "TOBIN";
    return {
        {"", "One year later. The orchard, below the border keep."},
        {"Garrick", "They've rebuilt the stair. The new one's wider."},
        {"Rowan", "He'd have complained about the cost."},
        {"Garrick", "He'd have been insufferable about you, my lord. To anyone who stood still long enough."},
        {"Rowan", "...I broke his sword, Garrick."},
        {"Garrick", "No. You finished it."},
        {"Mira", "Are you two coming? There's forty people and one pie, and " + eater + " has seen it!"},
        {"Rowan", "Hold the line, Garrick!"},
        {"Garrick", "Against " + shout + "? My lord, I'm only one man!"},
    };
}

Epilogue epilogueFor(const std::string& name) {
    static const std::map<std::string, Epilogue> all = {
        {"Rowan", {"Who Would Not Be King", "He took a chair near the draughty end of the table. The broken rapier hangs over the granary door at Millbrook. Children ask which battle it won. 'None,' he tells them. 'It's for mending.'"}},
        {"Mira", {"The Rider", "She founded the March's first riding school, and taught two hundred children to turn left. She learned to turn right at forty, and told no one but Rowan."}},
        {"Garrick", {"The Wall", "He laid down his shield at last. It made a fine tabletop. On cold nights he still stood at the stair for a while, then went in to where it was warm."}},
        {"Tobin", {"The Baker", "He burned every loaf for a month. In the second month people began to come from three villages away. He keeps his bow above the oven and claims it was eleven to nine."}},
        {"Elsa", {"The Lamplighter", "She taught fire to be small. There is a lantern on every road in the March now, and no traveler has been lost in the fen since."}},
        {"Pell", {"The High Road", "She flew the mail over Ember Peak in every weather. Clan villages that hadn't spoken in a century became dreadful gossips."}},
        {"Nia", {"The Needle", "She opened a house of healing with forty beds and her mother's sewing box by the door. Of all the names in the songs, hers comes last, because everybody stands up for it."}},
        {"Sable", {"The Honest Woman", "Put in charge of the treasury, on the grounds that nobody could steal from it but her. Nothing was ever missing. It nearly killed her."}},
        {"Rin", {"The Fifth Bowl", "She meant to sail home. She stopped for lunch. That was thirty years ago, and the inn has named the table."}},
        {"Hale", {"Paid in Full", "He sent Rowan the final bill, bound in leather. Every page was blank but the last, which said: 'We're even. Come fishing.'"}},
        {"Wren", {"The Huntress", "Her people hunt their own grounds again. Each autumn she leaves half a day's rations at the shrine, and says it is for the mountain's mood."}},
        {"Kael", {"First Place", "He raced Mira every spring for eleven years. When at last he won, he was so surprised that he fell off. They count it as a draw. They have four children."}},
        {"Bram", {"The Woodcutter", "He went home to the mill and never touched a battle-axe again. The village green has a statue of his wife. Strangers think it's a bear."}},
        {"Lyra", {"The Riding Healer", "She never went back to the abbey, but the abbey came to her. A road of small white houses runs across the March now, each a day's ride from the last."}},
        {"Quill", {"The Warden of the Ridge", "He still walks the high trails. Carved on a post at the summit is a tally: eleven. Someone keeps crossing it out."}},
        {"Ozric", {"The Schoolmaster", "He reopened his school with three chairs, then thirty. He is still rude to every one of them. They still bring him apples."}},
        {"Orin", {"The Scribe", "He wrote the history of the war, and all of these names. On the last page, in a large and careful hand: 'Orin was here.'"}},
        {"Ash", {"The Falcon Wing", "She went home to report, and it took a week, because they kept making her start again from the goblin."}},
        {"Dain", {"The Champion", "He wrote to Aldric's daughter to say that he had been afraid. She wrote back that she knew. The wedding was in June."}},
        {"Sera", {"The Free Wing", "She flies for no one, wherever she likes. She is home by supper. Her mother still has the spoon."}},
        {"Aldric", {"The Lord Who Shared", "He opened his granaries that winter, all of them, without being frowned at. He sleeps with the curtains open."}},
        {"Jory", {"The Keeper of Keys", "He wears an empty key ring on his belt. When children ask what it opened, he says, 'Everything.'"}},
        {"Grub", {"Sir Grub", "First goblin at the long table. He has a chair, a hat, and a bowl with his name on it. The peace with the Warrens has held ever since, mostly because of the soup."}},
        {"Tavik", {"The Last Fight", "Two hundred and six fights, then one that mattered. He grows pears now. A small knight in a large hat visits on Sundays, with bread."}},
        {"Sylvi", {"The Last Sentinel", "She unstrung her bow on the mountain. In the spring she planted a tree at the shut door, sat down under it, and, for the first time in two hundred years, took a nap."}},
        {"Maren", {"The Light on the Causeway", "The dead lay down that winter, and Maren meant to. But someone was late on the fen road, and it was dark. There has been one lamp out there ever since that nobody lights. Everybody waves."}},
        {"Blink", {"The Visitor", "...! ...!! ... ...!!! (The March's best scholars believe this means: 'It is warm here, and there is always somebody awake.')"}},
        {"Vesper", {"The Student", "She came to class early every day for a year. Then one morning she was late, and old Ozric had to leave the room for a moment."}},
    };
    auto it = all.find(name);
    return it == all.end() ? Epilogue{"Of the Ember March", "Went home, and was glad of it."} : it->second;
}

const char* storyClass(const std::string& name) {
    static const std::map<std::string, const char*> cls = {
        {"Malrec", "Sorcerer"}, {"Aurex", "First King"}, {"Veyra", "Cinder Queen"}, {"Voss", "Berserker"},
        {"Skrag", "Goblin Chief"}, {"Ommat", "Watcher"}, {"King Rowan", "First King"},
        {"The Gulp", "Ooze King"}, {"Hollin", "Gravekeeper"}, {"Winter", "Winter Queen"}, {"Old Scald", "Dragon"},
    };
    auto it = cls.find(name);
    return it == cls.end() ? "" : it->second;
}
