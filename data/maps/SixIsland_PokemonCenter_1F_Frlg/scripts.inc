SixIsland_PokemonCenter_1F_Frlg_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SixIsland_PokemonCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SixIsland_PokemonCenter_1F_OnFrame
	.byte 0

SixIsland_PokemonCenter_1F_OnTransition::
	setrespawn HEAL_LOCATION_SIX_ISLAND
	call_if_eq VAR_MAP_SCENE_SIX_ISLAND_POKEMON_CENTER_1F, 0, SixIsland_PokemonCenter_1F_EventScript_ShowRival
	end

SixIsland_PokemonCenter_1F_EventScript_ShowRival::
	checkplayergender
	goto_if_eq VAR_RESULT, FEMALE, SixIsland_PokemonCenter_1F_EventScript_ShowBrendan
	setvar VAR_OBJ_GFX_ID_F, OBJ_EVENT_GFX_MAY_NORMAL
	clearflag FLAG_HIDE_SIX_ISLAND_POKECENTER_RIVAL
	return

SixIsland_PokemonCenter_1F_EventScript_ShowBrendan::
	setvar VAR_OBJ_GFX_ID_F, OBJ_EVENT_GFX_BRENDAN_NORMAL
	clearflag FLAG_HIDE_SIX_ISLAND_POKECENTER_RIVAL
	return

SixIsland_PokemonCenter_1F_OnFrame::
	map_script_2 VAR_MAP_SCENE_SIX_ISLAND_POKEMON_CENTER_1F, 0, SixIsland_PokemonCenter_1F_EventScript_RivalScene
	.2byte 0

SixIsland_PokemonCenter_1F_EventScript_RivalScene::
	lockall
	checkplayergender
	goto_if_eq VAR_RESULT, FEMALE, SixIsland_PokemonCenter_1F_EventScript_BrendanScene
	textcolor NPC_TEXT_COLOR_FEMALE
	playbgm MUS_ENCOUNTER_MAY, 0
	call SixIsland_PokemonCenter_1F_EventScript_RivalApproach
	msgbox SixIsland_PokemonCenter_1F_Text_MayCantFillPokedexAroundHere
	goto SixIsland_PokemonCenter_1F_EventScript_RivalLeave
	end

SixIsland_PokemonCenter_1F_EventScript_BrendanScene::
	textcolor NPC_TEXT_COLOR_MALE
	playbgm MUS_ENCOUNTER_BRENDAN, 0
	call SixIsland_PokemonCenter_1F_EventScript_RivalApproach
	msgbox SixIsland_PokemonCenter_1F_Text_BrendanCantFillPokedexAroundHere
	goto SixIsland_PokemonCenter_1F_EventScript_RivalLeave
	end

SixIsland_PokemonCenter_1F_EventScript_RivalApproach::
	applymovement LOCALID_SIX_ISLAND_RIVAL, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	applymovement LOCALID_SIX_ISLAND_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_SIX_ISLAND_RIVAL, Common_Movement_Delay48
	waitmovement 0
	delay 25
	applymovement LOCALID_SIX_ISLAND_RIVAL, SixIsland_PokemonCenter_1F_Movement_RivalApproach
	waitmovement 0
	return

SixIsland_PokemonCenter_1F_EventScript_RivalLeave::
	closemessage
	applymovement LOCALID_PLAYER, SixIsland_PokemonCenter_1F_Movement_PlayerWatchRivalExit
	applymovement LOCALID_SIX_ISLAND_RIVAL, SixIsland_PokemonCenter_1F_Movement_RivalExit
	waitmovement 0
	fadedefaultbgm
	playse SE_EXIT
	delay 35
	removeobject LOCALID_SIX_ISLAND_RIVAL
	setflag FLAG_HIDE_SIX_ISLAND_POKECENTER_RIVAL
	setvar VAR_MAP_SCENE_SIX_ISLAND_POKEMON_CENTER_1F, 1
	releaseall
	end

SixIsland_PokemonCenter_1F_Movement_RivalApproach::
	walk_right
	walk_right
	walk_down
	walk_down
	step_end

SixIsland_PokemonCenter_1F_Movement_RivalExit::
	delay_16
	delay_4
	walk_down
	step_end

SixIsland_PokemonCenter_1F_Movement_PlayerWatchRivalExit::
	walk_left
	walk_in_place_faster_right
	step_end

SixIsland_PokemonCenter_1F_EventScript_Nurse::
	lock
	faceplayer
	call EventScript_PkmnCenterNurse_Frlg
	release
	end

SixIsland_PokemonCenter_1F_EventScript_Hiker::
	msgbox SixIsland_PokemonCenter_1F_Text_SomethingHiddenOnThisIsland, MSGBOX_NPC
	end

SixIsland_PokemonCenter_1F_EventScript_OldMan::
	msgbox SixIsland_PokemonCenter_1F_Text_SomeMonsEvolveByTradingWithHeldItem, MSGBOX_NPC
	end

SixIsland_PokemonCenter_1F_Text_SomethingHiddenOnThisIsland::
	.string "For ten years, I've searched for\n"
	.string "RUINS.\p"
	.string "No, make that twenty years.\p"
	.string "I get this feeling that there's\n"
	.string "something hidden on this island.$"

SixIsland_PokemonCenter_1F_Text_SomeMonsEvolveByTradingWithHeldItem::
	.string "You know of POKéMON that evolve\n"
	.string "only upon trading, yes?\p"
	.string "But did you know that there are\n"
	.string "still others?\p"
	.string "Some POKéMON evolve only when\n"
	.string "traded while holding specific items.$"

SixIsland_PokemonCenter_1F_Text_MayCantFillPokedexAroundHere::
	.string "MAY: {PLAYER}{KUN}!\n"
	.string "You're here, too?\p"
	.string "I was just checking my POKéDEX.\n"
	.string "There's still a lot of POKéMON that\l"
	.string "I've seen but haven't caught.\p"
	.string "It looks like we can't fill it by\n"
	.string "staying around just these parts.\p"
	.string "Maybe there are POKéMON we don't\n"
	.string "know about somewhere far away…\p"
	.string "I wonder where I should go look\n"
	.string "for POKéMON next?\p"
	.string "I think I'll head back to\n"
	.string "LITTLEROOT for a little while.\l"
	.string "DAD's waiting on my notes.\p"
	.string "Let's meet again somewhere,\n"
	.string "{PLAYER}{KUN}!$"

SixIsland_PokemonCenter_1F_Text_BrendanCantFillPokedexAroundHere::
	.string "BRENDAN: Hey, it's {PLAYER}.\p"
	.string "I was just checking out my POKéDEX.\n"
	.string "It's looking pretty good, but there\l"
	.string "are still a lot of POKéMON left.\p"
	.string "Hanging around just these parts\n"
	.string "isn't going to fill it.\p"
	.string "There might be POKéMON we don't\n"
	.string "know about somewhere far away…\p"
	.string "Checking this POKéDEX out gives me\n"
	.string "the urge to hit the road again.\p"
	.string "I'm heading back toward LITTLEROOT.\n"
	.string "I'll raise my team on the way.\p"
	.string "If I see you out there, {PLAYER},\n"
	.string "I can pitch you a battle.$"

