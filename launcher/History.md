# Munkiki’s Castles · Notes and sources

In the game, choose **Game history** or press **H**. Use **C** or **Y** to
switch between English and Spanish. The in-game text is stored locally.

## The team and the 3410

Nokia asked IOMO to build a 3D puzzle game for its 3410. Programmer Nick Reed
recalls that he and a colleague he calls Slick worked alongside the handset
team in Copenhagen. One problem occupied them even on the walk back to their
hotel. How many polygons could they leave out without changing what the
player saw? Reed recalls a budget of roughly 32 KB and only a few hundred
visible polygons. [Nick Reed’s account](http://www.radivarl.com/work/2002.php)
and [his work history](http://www.radivarl.com/work/index.php).

The preserved game catalogue identifies the programmers as Nick Reed and
Nick Slaven. The MIDlet manifest names Nokia as vendor. MobyGames lists IOMO
as developer and Nokia Oyj as publisher. [Factory package catalogue](https://archive.org/details/Munkiki)
and [MobyGames](https://www.mobygames.com/game/157894/munkikis-castles/).

The 3410, codenamed Dragonfly, combined Java support with a 96 × 65 monochrome
screen. The game used Nokia’s M3D graphics interface. Club Nokia was a way to
get the game over WAP. The optional frame uses the [front photograph](https://cms.mobilephonemuseum.com/assets/bded37d6-0882-4c25-9baf-095197a47061.png) from the Mobile Phone Museum. Both views use the same cleaned photograph with a slim graphite border drawn around the LCD at runtime. [Mobile Phone Museum](https://www.mobilephonemuseum.com/phone-detail/nokia-3410)
and [GSMArena’s history of gaming phones](https://www.gsmarena.com/flashback_the_first_gaming_phones-news-47361.php).

## Preservation credits

- **Qwerty36078** shared an early copy in 2017, according to **dark_timur**.
  In 2018, **recompileorg** documented how FreeJ2ME identified missing 3D calls.
  This was a separate problem from recovering a JAR. [The 2018 discussion](https://www.reddit.com/r/emulation/comments/8iqq5k/comment/dzxdoqw/)
  and [the early copy’s catalogue record](https://archive.org/details/munkiki-castles).
- **Vanessa Summers** ([@VSummersNTPS](https://twitter.com/VSummersNTPS/status/1655636765896499225)) announced the recovery of 1.03 and 1.06 on May 8, 2023, as documented
  in [shy’s August 2023 account](https://www.shy.center/p/munkikis-castles-review).
  The article reports that a bug in the early copy prevented completion.
- **Bs0Dd** located language packages in Nokia’s WinTesla support software.
  The factory set contains eleven 1.06 variants and four 1.08 variants.
  [June 2023 catalogue](https://archive.org/details/Munkiki)
  and [the list of 15 builds](https://archive.org/details/munkikis-castles-15-builds-v1.06-v1.08).
- **Razvan** made the two full flash dumps using Lead’s kNok-Phoenix.
  **rno1** archived them in July 2023. **Tim A.** documented extracting the
  JARs from those dumps in August. Thanks to everyone who helped preserve
  the phones and their contents. [Full flash credits](https://archive.org/details/munkikiscastles_1.03_1.06_fullflash)
  and [JAR extraction record](https://archive.org/details/munkikis-castles-v-1.03-v-1.06).

## When the game stopped opening

On 24 October 2003, [autogiro](https://www.telefonguru.hu/keszulekek/keszulek-guru_nokia_3410.asp#:~:text=Sajna%20elszarodott%20a%20Munkikim) told the Hungarian Nokia 3410 forum Telefonguru that Munkiki had stopped opening. The error was `java.io.IOException:cant get jar entry`. The post mentions trouble with a second, downloaded game as well.

On 23 February 2004, [Joccy](https://www.telefonguru.hu/keszulekek/keszulek-guru_nokia_3410.asp#:~:text=nem%20akar%20rajta%20ind%C3%BAlni%20a%20Munkiki) reported seeing messages instead of the game when selecting Open. Joccy did not give the error text. Both posts are in the [Nokia 3410 discussion](https://www.telefonguru.hu/keszulekek/keszulek-guru_nokia_3410.asp). Search for the usernames and dates if the links do not scroll to the comments.

The first message indicates a failure to read an entry in the JAR. Neither player identified a version or established a cause. The reports do not establish that the failure was permanent or caused by a damaged save.

## A separate issue in castle 15

On 15 May 2023, [Abelardo González in 3DJuegos](https://www.3djuegos.com/moviles/noticias/tu-le-dabas-al-snake-tu-nokia-unos-pocos-privilegiados-tenian-este-juego-casi-perdido-ahora-tu-tambien-puedes-jugarlo-gratis) reported that players were stuck at castle 15 in 1.03 and could get past it in 1.06. [The account by shy](https://www.shy.center/p/munkikis-castles-review) describes a bug preventing completion in 1.0 without identifying a level.

### Map comparison

We compared the three local JARs labelled 1.00, 1.03 and 1.06. The first
manifest says simply “1”. All three map tables contain 30 castles and six
tutorial demonstrations, numbered 90 to 95. Castle 15 is the only map whose
record differs. Its length, including the ID, goes from 54 to 56 bytes.
The new record marks the block at (4, 0, 9) with an additional movement flag.
That is an observation about the map data. It does not by itself establish
the cause of every reported playthrough problem.

The eight data resources compared in 1.03 and 1.06 match byte for byte.
Their Java classes differ. This port uses **1.06 pack N**, with English,
Hungarian, Polish and Romanian texts. It does not claim support for other
language packs or versions. The map comparison is reproducible with
the source project’s test/compare_maps.py and the three original JARs.

### The secret key route (spoilers)

In Options → Progress → Level select, start at 15. Clearing the blocks on top of the lift lets Munkiki ride it up to the key. We saved at the start of the level, then tested the same route with each local pack N JAR on the project’s Java runtime. After Munkiki collected the key, both 1.03 and 1.06 attempted to read above the map at index 2196 in a 2048-element array. Both launched again in fresh processes and resumed the earlier save. The native Windows build continued to castle 16 with the key.

This route did not reproduce the launch failure reported by 3410 owners. Nor does it establish what caused the reported softlock on original hardware. The source project includes test/check_castle15.py for the Java runs and test/pad.py for the simulated controller run on Windows.
