# Actor attachment sets and representation models

[Names and their evidence](README.md)

These US names await review.

The [set lookup](../../../src/game/actors/actor_spawning_and_shots.c) takes a
**one-based set ID** from a spawn record, actor event or script.
It subtracts one to read gAttachmentSets. The pointer and count
there select one or two [16-byte entries](../../../src/game/data/game_data_8009CDD0.c).
The number in each set name is the ID a caller passes. The names
do not depend on the address or ordering of the entry arrays.

The 175 pointers are distinct. Sets 11, 14 and 56 have two entries
apiece. Byte 3 selects what to do with each entry.

| Kind | Path | Byte 2 | Byte 6 |
| --- | --- | --- | --- |
| 0 | Spawn a child actor | Interaction state | Initial animation ID |
| 1 | Attach a rigid model | Callback | Ignored, animation set is -1 |
| 2 | Attach an animated model | Callback | Animation set |

Byte 0 selects the model and byte 1 the joint. Kind 0 also passes
bytes 4 and 5 as the child flags and scale inheritance setting.
The other kinds pass the flags at 7, the three halfwords at 8
and the two parent bytes at 14 and 15 to
[attachment_create](../../../src/game/actors/actor_attachments.c). The same
[entry layout](../../../include/game_objects.h) also serves
removal. Removal looks up children by model and checks the
parent before it removes them.

In the tables, each pair is a model index followed by a joint.
Child indices refer to actor models. For the other entries the
model is in bank 09. A description in parentheses is the
[registry's](../../../config/model-semantic-names.json)
[appearance label](../assets/naming/model_name_confidence_review.md)
for segment zero. The labels help with visual lookup and do not
establish an actor's identity or whether the set is active.

## Appearance and expression

The [expression dispatcher](../../../src/game/actors/actor_expressions.c)
also uses one-based selectors. The [menu](../../../src/game/ui/menu_and_match_flow.c)
passes a character's appearance to the same function the actor
spawn path calls with player stat 1. Offsets 0x94 and 0x31C
match hiddenParts and extension in [Actor](../../../include/types.h).

| Was | Name | Evidence |
| --- | --- | --- |
| `func_15083384` | `actor_apply_appearance` | Sets or masks hidden parts by appearance, writes an extension byte in cases 37 and 38 and adds sets 118, 120 and 119 for cases 13, 14 and 15. |
| `D_8009D910` | `gExpressionAttachmentSetIds` | The getter for representation model 0 returns five set IDs. Selectors 1 through 5 pick sets 5, 6, 7, 10 and 11. |

## Representation models

Model defaults give the list number at byte 5. Each list name
uses its **first model**, which is also the fallback in
actor_get_override_or_base_representation_model. Automatic
selection and override selection are [separate](../assets/naming/actor_representation_selection_semantics.md).
Individual defaults determine how many entries are read.

| Was | Name | Evidence |
| --- | --- | --- |
| `D_80086CAC` | `gActorRepresentationModelLists` | The null first slot and five distinct lists supply representationModels in actor_apply_character_defaults. The surface sound event reads the first model of the selected list. |
| `D_8009CDD0` | `gActorModel0Representations` | List 1 holds 0, 1, 2, 3, 4, 130, 150. |
| `D_8009CDE0` | `gActorModel58Representations` | List 2 holds 58, 58, 58, 58, 58, 61. |
| `D_8009CDD8` | `gActorModel150Representations` | List 3 holds 150, 150, 150, 150, 150, 130. |
| `D_8009CDE8` | `gActorModel84Representations` | List 4 holds 84, 104. |
| `D_8009CDEC` | `gActorModel90Representations` | List 5 holds 90, 90, 90. |

## Pairs

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8009CED0` | `gAttachmentSet11ExpressionMixedPair` | 132 on 12, animation set 1 and 18 on 12 |
| `D_8009CEF0` | `gAttachmentSet14RigidPair` | 23 on 4 and 22 on 9 |
| `D_8009D450` | `gAttachmentSet56RigidPair` | 38 on 2 and 37 on 7 |

## Child actors

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8009CE20` | `gAttachmentSet2Child` | 48 on 11, state 18 |
| `D_8009CF10` | `gAttachmentSet15Child` | 64 on 9, state 5 |
| `D_8009D260` | `gAttachmentSet17Child` | 65 on 0, state 28 |
| `D_8009D3B0` | `gAttachmentSet46Child` | 47 on 9, state 28 |
| `D_8009D470` | `gAttachmentSet54Child` | 18 on 0, state 2 |
| `D_8009D390` | `gAttachmentSet79Child` | 29 on 9, state 28 |
| `D_8009D3A0` | `gAttachmentSet85Child` | 110 on 9, state 28 |
| `D_8009D480` | `gAttachmentSet134Child` | 137 on 9, state 38 |
| `D_8009D490` | `gAttachmentSet159Child` | 186 on 9, state 38 |

## Animated models

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8009CE50` | `gAttachmentSet5ExpressionAnimated` | 132 on 12, animation set 1 |
| `D_8009D270` | `gAttachmentSet19Animated` | 135 on 9, animation set 4 |
| `D_8009D2F0` | `gAttachmentSet26Animated` | 153 on 18, animation set 22 |
| `D_8009D290` | `gAttachmentSet28Animated` | 136 on 9, animation set 5 |
| `D_8009D000` | `gAttachmentSet31Animated` | 137 on 0, animation set 9 |
| `D_8009D1E0` | `gAttachmentSet35Animated` | 133 on 12 (Military helmet), animation set 2 |
| `D_8009D280` | `gAttachmentSet43Animated` | 131 on 19 (Three coloured balls), animation set 0 |
| `D_8009D170` | `gAttachmentSet51Animated` | 139 on 9 (Handled net), animation set 11 |
| `D_8009D030` | `gAttachmentSet55Animated` | 140 on 0, animation set 12 |
| `D_8009D040` | `gAttachmentSet58Animated` | 142 on 10, animation set 6 |
| `D_8009D050` | `gAttachmentSet59Animated` | 141 on 9, animation set 7 |
| `D_8009D080` | `gAttachmentSet64Animated` | 144 on 4, animation set 14 |
| `D_8009D070` | `gAttachmentSet65Animated` | 143 on 9, animation set 13 |
| `D_8009D090` | `gAttachmentSet66Animated` | 145 on 0, animation set 15 |
| `D_8009D130` | `gAttachmentSet67Animated` | 146 on 18, animation set 16 |
| `D_8009D140` | `gAttachmentSet70Animated` | 147 on 14, animation set 16 |
| `D_8009D160` | `gAttachmentSet71Animated` | 149 on 2, animation set 17 |
| `D_8009D110` | `gAttachmentSet84Animated` | 151 on 21, animation set 20 |
| `D_8009D2A0` | `gAttachmentSet91Animated` | 152 on 9, animation set 5 |
| `D_8009D150` | `gAttachmentSet94Animated` | 148 on 14, animation set 16 |
| `D_8009D320` | `gAttachmentSet103Animated` | 156 on 12, animation set 25 |
| `D_8009D300` | `gAttachmentSet104Animated` | 154 on 18, animation set 24 |
| `D_8009D310` | `gAttachmentSet116Animated` | 155 on 9, animation set 25 |
| `D_8009D340` | `gAttachmentSet117Animated` | 157 on 9, animation set 26 |
| `D_8009D8A0` | `gAttachmentSet132Animated` | 158 on 9, animation set 27 |
| `D_8009D330` | `gAttachmentSet143Animated` | 155 on 9, animation set 25 |
| `D_8009D350` | `gAttachmentSet144Animated` | 157 on 9, animation set 26 |
| `D_8009D2B0` | `gAttachmentSet168Animated` | 152 on 9, animation set 5 |
| `D_8009D2D0` | `gAttachmentSet169Animated` | 159 on 0, animation set 28 |
| `D_8009D2C0` | `gAttachmentSet171Animated` | 159 on 0, animation set 28 |
| `D_8009D060` | `gAttachmentSet172Animated` | 141 on 9, animation set 7 |

## Rigid models

| Was | Name | Evidence |
| --- | --- | --- |
| `D_8009CDF0` | `gAttachmentSet1Rigid` | 12 on 15 |
| `D_8009CE30` | `gAttachmentSet3Rigid` | 14 on 6 |
| `D_8009CE40` | `gAttachmentSet4Rigid` | 13 on 16 (Bottle) |
| `D_8009CE60` | `gAttachmentSet6ExpressionRigid` | 15 on 12 |
| `D_8009CE70` | `gAttachmentSet7ExpressionRigid` | 16 on 12 |
| `D_8009CE80` | `gAttachmentSet8Rigid` | 17 on 4 |
| `D_8009CE90` | `gAttachmentSet9Rigid` | 19 on 21 |
| `D_8009CEB0` | `gAttachmentSet10ExpressionRigid` | 18 on 12 |
| `D_8009CEA0` | `gAttachmentSet12Rigid` | 20 on 18 (Lighter-fluid container) |
| `D_8009CEC0` | `gAttachmentSet13Rigid` | 21 on 9 |
| `D_8009CF20` | `gAttachmentSet16Rigid` | 24 on 9 (Frying pan) |
| `D_8009CE10` | `gAttachmentSet18Rigid` | 12 on 15 |
| `D_8009D540` | `gAttachmentSet20Rigid` | 62 on 2 |
| `D_8009CF30` | `gAttachmentSet21Rigid` | 25 on 9 (Yellow handheld console) |
| `D_8009CFB0` | `gAttachmentSet22Rigid` | 65 on 9 (Revolver) |
| `D_8009D570` | `gAttachmentSet23Rigid` | 66 on 12 |
| `D_8009D530` | `gAttachmentSet24Rigid` | 63 on 2 |
| `D_8009D500` | `gAttachmentSet25Rigid` | 64 on 4 |
| `D_8009D5C0` | `gAttachmentSet27Rigid` | 68 on 2 |
| `D_8009CF40` | `gAttachmentSet29Rigid` | 26 on 4 |
| `D_8009CF50` | `gAttachmentSet30Rigid` | 27 on 9 |
| `D_8009D010` | `gAttachmentSet32Rigid` | 28 on 9 (Mask and snorkel) |
| `D_8009D4D0` | `gAttachmentSet33Rigid` | 122 on 9 |
| `D_8009D1D0` | `gAttachmentSet34Rigid` | 124 on 0 (Wrapped-handle knife) |
| `D_8009CFC0` | `gAttachmentSet36Rigid` | 32 on 9 |
| `D_8009D5A0` | `gAttachmentSet37Rigid` | 70 on 12 (Black gas mask) |
| `D_8009D5B0` | `gAttachmentSet38Rigid` | 71 on 12 (Green gas mask) |
| `D_8009D180` | `gAttachmentSet39Rigid` | 31 on 9 |
| `D_8009D190` | `gAttachmentSet40Rigid` | 33 on 9 |
| `D_8009D1B0` | `gAttachmentSet41Rigid` | 34 on 4 |
| `D_8009D1C0` | `gAttachmentSet42Rigid` | 35 on 0 |
| `D_8009CFF0` | `gAttachmentSet44Rigid` | 76 on 4 |
| `D_8009D590` | `gAttachmentSet45Rigid` | 67 on 9 |
| `D_8009D1A0` | `gAttachmentSet47Rigid` | 123 on 9 (Bone-handled knife) |
| `D_8009D8C0` | `gAttachmentSet48Rigid` | 121 on 12 (Black sunglasses) |
| `D_8009D370` | `gAttachmentSet49Rigid` | 79 on 0 |
| `D_8009D380` | `gAttachmentSet50Rigid` | 78 on 0 |
| `D_8009D5D0` | `gAttachmentSet52Rigid` | 69 on 2 |
| `D_8009D020` | `gAttachmentSet53Rigid` | 36 on 0 |
| `D_8009D3C0` | `gAttachmentSet57Rigid` | 39 on 2 |
| `D_8009D3E0` | `gAttachmentSet60Rigid` | 40 on 12 |
| `D_8009D420` | `gAttachmentSet61Rigid` | 41 on 9 |
| `D_8009D400` | `gAttachmentSet62Rigid` | 43 on 12 (Crown) |
| `D_8009D410` | `gAttachmentSet63Rigid` | 44 on 4 (Travel suitcase) |
| `D_8009D1F0` | `gAttachmentSet68Rigid` | 29 on 12 (Cigar) |
| `D_8009D220` | `gAttachmentSet69Rigid` | 45 on 23 |
| `D_8009D230` | `gAttachmentSet72Rigid` | 46 on 16 |
| `D_8009D240` | `gAttachmentSet73Rigid` | 150 on 18 |
| `D_8009D250` | `gAttachmentSet74Rigid` | 47 on 23 |
| `D_8009D0F0` | `gAttachmentSet75Rigid` | 48 on 9 |
| `D_8009D120` | `gAttachmentSet76Rigid` | 49 on 9 |
| `D_8009D0A0` | `gAttachmentSet77Rigid` | 50 on 0 |
| `D_8009D0C0` | `gAttachmentSet78Rigid` | 50 on 0 |
| `D_8009D0D0` | `gAttachmentSet80Rigid` | 51 on 0 |
| `D_8009D3D0` | `gAttachmentSet81Rigid` | 53 on 2 |
| `D_8009D0E0` | `gAttachmentSet82Rigid` | 52 on 9 |
| `D_8009D100` | `gAttachmentSet83Rigid` | 54 on 51 |
| `D_8009D4A0` | `gAttachmentSet86Rigid` | 55 on 9 (Chainsaw) |
| `D_8009D4B0` | `gAttachmentSet87Rigid` | 56 on 9 |
| `D_8009D4E0` | `gAttachmentSet88Rigid` | 58 on 9 (Curved sword) |
| `D_8009D510` | `gAttachmentSet89Rigid` | 60 on 3 |
| `D_8009D550` | `gAttachmentSet90Rigid` | 59 on 40 |
| `D_8009D520` | `gAttachmentSet92Rigid` | 61 on 1 (Paired red canisters) |
| `D_8009D560` | `gAttachmentSet93Rigid` | 59 on 0 |
| `D_8009D5E0` | `gAttachmentSet95Rigid` | 72 on 17 |
| `D_8009D5F0` | `gAttachmentSet96Rigid` | 73 on 9 (Green ring-pull can) |
| `D_8009D580` | `gAttachmentSet97Rigid` | 67 on 9 |
| `D_8009D600` | `gAttachmentSet98Rigid` | 74 on 19 |
| `D_8009D720` | `gAttachmentSet99Rigid` | 77 on 9 |
| `D_8009D710` | `gAttachmentSet100Rigid` | 75 on 4 (Flashlight) |
| `D_8009D200` | `gAttachmentSet101Rigid` | 30 on 9 |
| `D_8009D210` | `gAttachmentSet102Rigid` | 80 on 9 |
| `D_8009D360` | `gAttachmentSet105Rigid` | 81 on 19 |
| `D_8009D610` | `gAttachmentSet106Rigid` | 82 on 14 |
| `D_8009D620` | `gAttachmentSet107Rigid` | 83 on 0 (Scalpel) |
| `D_8009D630` | `gAttachmentSet108Rigid` | 84 on 14 (Syringe) |
| `D_8009D640` | `gAttachmentSet109Rigid` | 85 on 0 |
| `D_8009D8D0` | `gAttachmentSet110Rigid` | 125 on 15 (White mug) |
| `D_8009D8E0` | `gAttachmentSet111Rigid` | 126 on 11 |
| `D_8009D650` | `gAttachmentSet112Rigid` | 86 on 4 |
| `D_8009D6E0` | `gAttachmentSet113Rigid` | 87 on 14 |
| `D_8009D6F0` | `gAttachmentSet114Rigid` | 88 on 1 |
| `D_8009D700` | `gAttachmentSet115Rigid` | 89 on 0 |
| `D_8009D660` | `gAttachmentSet118AppearanceRigid` | 90 on 12, appearance 13 |
| `D_8009D670` | `gAttachmentSet119AppearanceRigid` | 91 on 12, appearance 15 |
| `D_8009D680` | `gAttachmentSet120AppearanceRigid` | 92 on 12, appearance 14 |
| `D_8009D690` | `gAttachmentSet121Rigid` | 93 on 23 (Skull bandana) |
| `D_8009D6D0` | `gAttachmentSet122Rigid` | 93 on 0 (Skull bandana) |
| `D_8009D6A0` | `gAttachmentSet123Rigid` | 95 on 9 |
| `D_8009D6C0` | `gAttachmentSet124Rigid` | 94 on 12 |
| `D_8009D730` | `gAttachmentSet125Rigid` | 96 on 23 (Open milk carton) |
| `D_8009D740` | `gAttachmentSet126Rigid` | 97 on 9 |
| `D_8009D750` | `gAttachmentSet127Rigid` | 99 on 4 (Headphones) |
| `D_8009D760` | `gAttachmentSet128Rigid` | 98 on 44 |
| `D_8009D770` | `gAttachmentSet129Rigid` | 100 on 23 |
| `D_8009D440` | `gAttachmentSet130Rigid` | 101 on 9 |
| `D_8009CE00` | `gAttachmentSet131Rigid` | 12 on 10 |
| `D_8009D780` | `gAttachmentSet133Rigid` | 102 on 9 |
| `D_8009D8B0` | `gAttachmentSet135Rigid` | 104 on 9 |
| `D_8009D0B0` | `gAttachmentSet136Rigid` | 50 on 0 |
| `D_8009D790` | `gAttachmentSet137Rigid` | 103 on 9 |
| `D_8009D7A0` | `gAttachmentSet138Rigid` | 105 on 9 |
| `D_8009D7B0` | `gAttachmentSet139Rigid` | 106 on 9 |
| `D_8009CFA0` | `gAttachmentSet140Rigid` | 107 on 23 |
| `D_8009CF80` | `gAttachmentSet141Rigid` | 108 on 23 |
| `D_8009D7D0` | `gAttachmentSet142Rigid` | 109 on 4 |
| `D_8009CF90` | `gAttachmentSet145Rigid` | 35 on 12 |
| `D_8009CFE0` | `gAttachmentSet146Rigid` | 32 on 14 |
| `D_8009D430` | `gAttachmentSet147Rigid` | 42 on 0 (Toilet-paper roll) |
| `D_8009D7E0` | `gAttachmentSet148Rigid` | 110 on 9 |
| `D_8009D7F0` | `gAttachmentSet149Rigid` | 111 on 4 (Drumstick) |
| `D_8009D810` | `gAttachmentSet150Rigid` | 112 on 9 (Hexagonal dumbbell) |
| `D_8009D830` | `gAttachmentSet151Rigid` | 113 on 9 (Scythe) |
| `D_8009D840` | `gAttachmentSet152Rigid` | 117 on 0 |
| `D_8009D860` | `gAttachmentSet153Rigid` | 118 on 14 (Red-tipped scalpel) |
| `D_8009D870` | `gAttachmentSet154Rigid` | 114 on 4 (Pitchfork) |
| `D_8009D880` | `gAttachmentSet155Rigid` | 115 on 9 |
| `D_8009D890` | `gAttachmentSet156Rigid` | 116 on 12 |
| `D_8009D850` | `gAttachmentSet157Rigid` | 119 on 4 |
| `D_8009D3F0` | `gAttachmentSet158Rigid` | 120 on 9 |
| `D_8009D4C0` | `gAttachmentSet160Rigid` | 57 on 14 |
| `D_8009D6B0` | `gAttachmentSet161Rigid` | 127 on 14 |
| `D_8009D800` | `gAttachmentSet162Rigid` | 111 on 0 (Drumstick) |
| `D_8009D820` | `gAttachmentSet163Rigid` | 112 on 0 (Hexagonal dumbbell) |
| `D_8009CF60` | `gAttachmentSet164Rigid` | 26 on 4 |
| `D_8009CF70` | `gAttachmentSet165Rigid` | 27 on 9 |
| `D_8009D4F0` | `gAttachmentSet166Rigid` | 58 on 9 (Curved sword) |
| `D_8009D8F0` | `gAttachmentSet167Rigid` | 128 on 2 |
| `D_8009D2E0` | `gAttachmentSet170Rigid` | 129 on 0 |
| `D_8009D7C0` | `gAttachmentSet173Rigid` | 106 on 9 |
| `D_8009CFD0` | `gAttachmentSet174Rigid` | 32 on 9 |
| `D_8009D900` | `gAttachmentSet175Rigid` | 130 on 14 |
