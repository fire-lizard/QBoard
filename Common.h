#pragma once

enum EngineProtocol
{
	XBoard, UCI, UCCI, Qianhong, USI
};

enum GameFormat
{
	PGN, WXF, PSN, CSA, KIF, KI2
};

enum GameVariant
{
    Chess, CapablancaChess, GothicChess, JanusChess, ChancellorChess, ModernChess, GrandChess, OmegaChess, NightriderChess, CourierChess,
	AmazonChess, AtomicChess, CylinderChess, KnightmateChess, MusketeerChess, SeirawanChess, FalconChess, CrazyHouse, GrandeAcedrex, EmbassyChess, MaharajaChess,
	GreatChess, UltimaChess, Xiangqi,
	Janggi, Shatar, Shatranj, Makruk, Sittuyin, Shogi, MicroShogi, KyotoShogi, MiniShogi, JudkinShogi, WhaleShogi, ToriShogi, EuroShogi,
	YariShogi, HeianShogi, ShoShogi, CrazyWa, ChuShogi, HeianDaiShogi, DaiShogi, TenjikuShogi, DaiDaiShogi, MakaDaiDaiShogi, KoShogi, TaiShogi
};

enum PieceColour
{
	White, Black
};

enum PieceStyle
{
	European, Mnemonic, Asian, Asian2, Asian3, Asian4, Asian5
};

enum EngineOutput
{
	Concise, Verbose
};

enum PieceType
{
    // Chess Pieces
    None, King, Queen, Rook, Bishop, Knight, Pawn,
    // Shogi pieces
    DragonKing, DragonHorse, Gold, Silver, Lance, PromotedLance, PromotedKnight, PromotedSilver, Tokin,
    // Chu Shogi Pieces
    Lion, VerticalMover, SideMover, ReverseChariot, Kylin, Phoenix, Elephant, Prince, Tiger, Copper,
    Leopard, GoBetween, Eagle, Falcon, FlyingOx, FreeBoar, FlyingStag, WhiteHorse, Whale,
    // Dai Shogi pieces
	ViolentOx, FlyingDragon, AngryBoar, CatSword, EvilWolf, Iron, Stone,
	// Wa Shogi pieces
	PloddingOx, LiberatedHorse, HeavenlyHorse, SwoopingOwl, CloudEagle, StruttingCrow, FlyingFalcon, FlyingCock, RaidingFalcon, FlyingGoose,
	ClimbingMonkey, Dog, BearEyes, RunningRabbit, TreacherousFox, TenaciousFalcon,
	// Tenjiku Shogi pieces
	ViceGeneral, GreatGeneral, BishopGeneral, RookGeneral, MultiGeneral, FreeEagle, LionHawk, SideSoldier, VerticalSoldier, ChariotSoldier,
	WaterBuffalo, HeavenlyTetrarch, FireDemon,
	// Dai Dai Shogi Pieces
	BlindMonkey, BlueDragon, Dove, EasternBarbarian, WesternBarbarian, SouthernBarbarian, NorthernBarbarian, EnchantedBadger, EnchantedFox,
	FragrantElephant, FreeDemon, FreeDreamEater, FuriousFiend, GoldenBird, GreatElephant, HowlingDog, LeftGeneral, RightGeneral, Tengu,
	NeighboringKing, OldKite, PoisonousSnake, PrancingStag, RacingChariot, RushingBird, SavageTiger, Yaksha, SquareMover, StandardBearer,
	ViolentBear, WhiteElephant, WhiteTiger, Wood, FlyingHorse,
	// Maka Dai Dai Shogi Pieces
	GreatDragon, MountainWitch, WizardStork, LionDog, Deva, DarkSpirit, Tile, Earth, CoiledSerpent, RecliningDragon, ChineseCock, BuddhistDevil,
	OldMonkey, BlindBear, Wrestler, Guardian, BuddhistSpirit, OldRat, Donkey, Capricorn, HookMover, SideFlier, LeftChariot, RightChariot, Emperor,
	TeachingKing, FreeGold, FreeSilver, FreeCopper, FreeIron, FreeTile, FreeStone, FreeEarth, FreeGo, FreeTiger, FreeLeopard, FreeSerpent,
	FreeDragon, FreeWolf, FreeCat, FreeBear, Bat,
	// Tai Shogi Pieces
	RamHeadSoldier, GoldenDeer, SilverHare, VermillionSparrow, TurtleSnake, Soldier, Peacock, FierceEagle, SideDragon,
	// Ko Shogi Pieces
	MiddleTroop, Drum, Thunderclap, Flag, RoamingAssault, CompanyCommander, ViceCommissioner, PoisonFlame, DoubleKylin, DoublePhoenix, TaoistPriest,
	SpiritualMonk, ExtensiveFog, HolyLight, AdvanceGuard, RearGuard, SkywardNet, EarthwardNet, RisingDragon, WingedTiger, FlyingHawk, Chariot, Vanguard,
    Longbow, LongbowKnight, Crossbow, CrossbowKnight, Cannon, CannonCarriage, FrankishCannon, DivineCarriage, KnightCaptain, WingedHorse, ShieldCaptain,
    // Gothic Chess Pieces
    Chancellor, Archbishop,
    // Omega Chess Pieces
    Champion, Wizard,
	// Nightrider Chess Piece
	Nightrider,
	// Tori Shogi Pieces
    Crane, Pheasant, LeftQuail, RightQuail, Goose,
    // Whale Shogi Pieces
    GreyWhale, Porpoise, Narwhal, Humpback, BlueWhale,
    // Yari Shogi Pieces
    YariKnight, YariGold, YariSilver, YariBishop, YariRook,
    // Grande Acedrex Pieces
    Aanca, Giraffe, Crocodile, Unicorn,
    // Courier Chess Pieces
    Sage, Schleich, Courier,
	// Musketeer Chess Pieces
	Fortress, Spider,
	// Great Chess Piece
	Amazon,
	// Ultima Pieces
	Withdrawer, LongLeaper, Coordinator, Immobilizer, Chameleon
};

enum Direction
{
	NorthWest, North, NorthEast, East, SouthEast, South, SouthWest, West
};

inline GameVariant chessVariants[] = { Chess, CapablancaChess, GothicChess, JanusChess, GrandChess, OmegaChess, NightriderChess, SeirawanChess, FalconChess,
	                                   CrazyHouse, ChancellorChess, ModernChess, MusketeerChess, AmazonChess, AtomicChess, CylinderChess, KnightmateChess,
	                                   EmbassyChess, MaharajaChess, GreatChess, UltimaChess };

inline GameVariant shogiVariants[] = { MicroShogi, KyotoShogi, Shogi, MiniShogi, JudkinShogi, WhaleShogi, ToriShogi, EuroShogi, YariShogi, HeianShogi,
                                       ChuShogi, HeianDaiShogi, DaiShogi, ShoShogi, CrazyWa, TenjikuShogi, DaiDaiShogi, MakaDaiDaiShogi, KoShogi, TaiShogi };

inline PieceType lionPieces[] = { Lion, Eagle, Falcon, LionHawk, FreeEagle, LionDog, TeachingKing, BuddhistSpirit,
								  FuriousFiend, RoamingAssault, RisingDragon, WingedTiger, FlyingHawk,
								  Thunderclap, KnightCaptain, WingedHorse, ExtensiveFog, HolyLight, DoubleKylin, DoublePhoenix };

inline PieceType KoShogiPieces[] = { King, Prince, Queen, Rook, Bishop, Gold, Silver, Copper, FlyingOx, FreeBoar, VerticalMover, DragonHorse, DragonKing, Pawn,
									 CatSword, Leopard, FlyingStag, Tiger, Elephant, Phoenix, Kylin, Knight, MiddleTroop, Drum, Thunderclap, Flag, RoamingAssault,
									 CompanyCommander, ViceCommissioner, PoisonFlame, Lion, DoubleKylin, DoublePhoenix, TaoistPriest, SpiritualMonk,
									 ExtensiveFog, HolyLight, AdvanceGuard, RearGuard, SkywardNet, EarthwardNet, RisingDragon, WingedTiger, FlyingHawk,
									 Longbow, LongbowKnight, Crossbow, CrossbowKnight, Cannon, CannonCarriage, FrankishCannon, DivineCarriage,
									 KnightCaptain, WingedHorse, ShieldCaptain, Chariot, Vanguard };

inline PieceType MakaDaiDaiShogiPieces[] = { King, Gold, Silver, Copper, Iron, Tile, Stone, Earth, Elephant, Prince, Tiger, Leopard, CatSword, Lion,
											 Phoenix, Kylin, EvilWolf, AngryBoar, Queen, DragonHorse, DragonKing, Lance, ReverseChariot, FlyingDragon,
											 Knight, Bishop, Rook, SideMover, VerticalMover, Pawn, Deva, DarkSpirit, CoiledSerpent, FuriousFiend,
											 RecliningDragon, ChineseCock, OldMonkey, BlindBear, Wrestler, Guardian, BuddhistSpirit, OldRat, Donkey,
											 Capricorn, HookMover, SideFlier, LeftChariot, RightChariot, Emperor, TeachingKing, FreeGold, FreeSilver,
											 FreeCopper, FreeIron, FreeTile, FreeStone, FreeEarth, FreeTiger, FreeLeopard, FreeSerpent, FreeDragon,
											 FreeWolf, FreeCat, FreeBear, FreeBoar, FreeGo, Bat, MountainWitch, WizardStork, LionDog, GreatDragon,
	                                         GoBetween, GoldenBird, ViolentOx, Yaksha, BuddhistDevil };

inline PieceType DaiDaiShogiPieces[] = { King, Lion, WaterBuffalo, Queen, DragonHorse, DragonKing, CatSword, FlyingDragon, Phoenix, Kylin, Bishop, Rook,
										 SideMover, VerticalMover, ReverseChariot, ViolentOx, Lance, AngryBoar, Gold, Silver, Leopard, Copper, Iron,
										 Stone, EvilWolf, Pawn, BlindMonkey, BlueDragon, Dove, EasternBarbarian, WesternBarbarian, SouthernBarbarian,
										 NorthernBarbarian, EnchantedBadger, EnchantedFox, FragrantElephant, FreeDemon, FreeDreamEater, FuriousFiend,
										 GoldenBird, GreatDragon, GreatElephant, HookMover, HowlingDog, LeftChariot, RightChariot, LeftGeneral, RightGeneral,
										 Tengu, NeighboringKing, OldKite, OldRat, PoisonousSnake, PrancingStag, RacingChariot, RushingBird,
										 SavageTiger, Yaksha, SquareMover, StandardBearer, ViolentBear, WhiteElephant, WhiteTiger,
										 MountainWitch, WizardStork, Wood, LionDog, FlyingHorse };

inline PieceType TaiShogiPieces[] = { Emperor, Elephant, Prince, TeachingKing, BuddhistSpirit, Deva, DarkSpirit, Tengu, HookMover, OldKite, PoisonousSnake,
	GreatElephant, FuriousFiend, LionDog, Lion, EasternBarbarian, WesternBarbarian, SouthernBarbarian, NorthernBarbarian, FragrantElephant, WhiteElephant,
	FreeDreamEater, FreeDemon, WaterBuffalo, RushingBird, Queen, StandardBearer, FlyingHorse, NeighboringKing, MountainWitch, WizardStork, BlindMonkey,
	ChineseCock, Dove, EnchantedBadger, OldRat, RacingChariot, SquareMover, PrancingStag, GoldenBird, GreatDragon, Phoenix, Kylin, Capricorn, Bishop, Rook,
	Wrestler, Guardian, BuddhistDevil, Yaksha, FlyingDragon, VerticalMover, SideMover, Knight, Donkey, Falcon, Eagle, FlyingOx, DragonKing, DragonHorse,
	WhiteHorse, Whale, WhiteTiger, BlueDragon, LeftChariot, RightChariot, ViolentOx, ViolentBear, ReverseChariot, BlindBear, Tiger, Leopard, RecliningDragon,
	OldMonkey, EvilWolf, CoiledSerpent, AngryBoar, CatSword, LeftGeneral, RightGeneral, Gold, Silver, Copper, Iron, Tile, Stone, Wood, Earth, GoBetween,
	HowlingDog, Lance, Pawn, RamHeadSoldier, GoldenDeer, SilverHare, VermillionSparrow, TurtleSnake, Soldier, Peacock, FierceEagle, SideDragon };

inline PieceType WaShogiPieces[] = { Lance, Dog, StruttingCrow, FlyingGoose, Gold, King, Silver, FlyingCock, SwoopingOwl, ClimbingMonkey, LiberatedHorse,
									 FlyingFalcon, SideMover, CloudEagle, TreacherousFox, RunningRabbit, Pawn, Tokin, Rook, PloddingOx, HeavenlyHorse,
									 RaidingFalcon, Elephant, BearEyes, TenaciousFalcon };

inline PieceType ChuShogiPieces[] = { King, Lion, Queen, DragonKing, DragonHorse, Rook, Bishop, VerticalMover, SideMover, ReverseChariot, Lance, Kylin, Phoenix,
									  Elephant, Tiger, Leopard, Gold, Silver, Copper, GoBetween, Pawn, Tokin, Prince, Eagle, Falcon, FlyingOx, FreeBoar,
									  FlyingStag, WhiteHorse, Whale };

inline PieceType DaiShogiPieces[] = { King, Lion, Queen, DragonKing, DragonHorse, Rook, Bishop, VerticalMover, SideMover, ReverseChariot, Lance, Kylin, Phoenix,
									  Elephant, Tiger, Leopard, Gold, Silver, Copper, GoBetween, Pawn, CatSword, EvilWolf, Iron, Stone, Tokin, Prince,
									  Eagle, Falcon, FlyingOx, FreeBoar, FlyingStag, WhiteHorse, Whale, Knight, ViolentOx, FlyingDragon, AngryBoar };

inline PieceType TenjikuShogiPieces[] = { King, Lion, Queen, DragonKing, DragonHorse, Rook, Bishop, VerticalMover, SideMover, ReverseChariot, Lance, Kylin, Phoenix,
										  Elephant, Tiger, Leopard, Gold, Silver, Copper, Iron, Pawn, Tokin, Prince, Eagle, Falcon, FlyingOx, FreeBoar,
										  FlyingStag, WhiteHorse, Whale, Dog, Knight, ViceGeneral, GreatGeneral, BishopGeneral, RookGeneral, MultiGeneral,
										  FreeEagle, LionHawk, SideSoldier, VerticalSoldier, ChariotSoldier, WaterBuffalo, HeavenlyTetrarch, FireDemon };

inline PieceType ChessPieces[] = { King, Queen, Bishop, Knight, Rook, Pawn };

inline PieceType GothicChessPieces[] = { King, Queen, Bishop, Knight, Rook, Pawn, Chancellor, Archbishop };

inline PieceType GreatChessPieces[] = { King, Queen, Bishop, Knight, Rook, Pawn, Chancellor, Archbishop, Amazon };

inline PieceType UltimaChessPieces[] = { King, Withdrawer, Chameleon, LongLeaper, Coordinator, Immobilizer, Pawn };

inline PieceType JanusChessPieces[] = { King, Queen, Bishop, Knight, Rook, Pawn, Archbishop };

inline PieceType ChancellorChessPieces[] = { King, Queen, Bishop, Knight, Rook, Pawn, Chancellor };

inline PieceType OmegaChessPieces[] = { King, Queen, Bishop, Knight, Rook, Pawn, Champion, Wizard };

inline PieceType NightriderChessPieces[] = { King, Queen, Bishop, Nightrider, Rook, Pawn };

inline PieceType KnightmateChessPieces[] = { King, Queen, Bishop, Silver, Rook, Pawn };

inline PieceType FalconChessPieces[] = { King, Queen, Falcon, Bishop, Knight, Rook, Pawn };

inline PieceType CourierChessPieces[] = { King, Queen, Bishop, Knight, Rook, Pawn, Sage, Schleich, Courier };

inline PieceType MusketeerChessPieces[] = {	King, Queen, Bishop, Knight, Rook, Pawn, Chancellor, Archbishop,
											Leopard, Cannon, Unicorn, FlyingDragon, Elephant, Eagle, Fortress, Spider };

inline PieceType GrandeAcedrexPieces[] = { King, Aanca, Giraffe, Crocodile, Unicorn, Lion, Rook, Pawn };

inline PieceType ShatranjPieces[] = { King, Queen, Bishop, Knight, Rook, Pawn };

inline PieceType ShatarPieces[] = { King, Queen, Bishop, Knight, Rook, Pawn };

inline PieceType SittuyinPieces[] = { King, Queen, Bishop, Knight, Rook, Pawn };

inline PieceType MakrukPieces[] = { King, Queen, Silver, Knight, Rook, Pawn };

inline PieceType XiangqiPieces[] = { King, Silver, Elephant, Knight, Rook, Cannon, Pawn };

inline PieceType ShogiPieces[] = { King, Gold, Silver, Knight, Lance, Rook, Bishop, Pawn,
								   PromotedLance, PromotedKnight, PromotedSilver, Tokin,
								   DragonHorse, DragonKing };

inline PieceType ShoShogiPieces[] = { King, Gold, Silver, Knight, Lance, Elephant, Rook, Bishop, Pawn,
									  PromotedLance, PromotedKnight, PromotedSilver, Tokin, Prince,
									  DragonHorse, DragonKing };

inline PieceType MicroShogiPieces[] = { King, Gold, Silver, Rook, Bishop, Pawn, Lance, Tokin, Knight };

inline PieceType MiniShogiPieces[] = { King, Gold, Silver, Rook, Bishop, Pawn, PromotedSilver, Tokin, DragonHorse, DragonKing };

inline PieceType JudkinsShogiPieces[] = { King, Gold, Silver, Knight, Rook, Bishop, Pawn, PromotedKnight, PromotedSilver, Tokin, DragonHorse, DragonKing };

inline PieceType WhaleShogiPieces[] = { King, DragonKing, GreyWhale, Porpoise, Narwhal, Humpback, BlueWhale, Pawn };

inline PieceType ToriShogiPieces[] = { King, Falcon, Crane, Pheasant, LeftQuail, RightQuail, Pawn, Eagle, Goose };

inline PieceType EuroShogiPieces[] = { King, Gold, Bishop, Knight, PromotedKnight, Rook, Pawn, Tokin, DragonHorse, DragonKing };

inline PieceType YariShogiPieces[] = { King, Rook, Pawn, YariKnight, YariGold, YariSilver, YariBishop, YariRook };

inline PieceType HeianShogiPieces[] = { King, Pawn, Knight, Gold, Silver, Lance };

inline PieceType HeianDaiShogiPieces[] = { King, Pawn, Knight, Gold, Silver, Copper, Iron, GoBetween, SideMover, Lance, Tiger, FlyingDragon, ReverseChariot };

inline char CHESSFEN[] = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";

inline char CAPABLANCAFEN[] = "rnabqkbcnr/pppppppppp/10/10/10/10/PPPPPPPPPP/RNABQKBCNR w KQkq - 0 1";

inline char GOTHICFEN[] = "rnbqckabnr/pppppppppp/10/10/10/10/PPPPPPPPPP/RNBQCKABNR w KQkq - 0 1";

inline char JANUSFEN[] = "ranbqkbnar/pppppppppp/10/10/10/10/PPPPPPPPPP/RANBQKBNAR w KQkq - 0 1";

inline char CHANCELLORFEN[] = "rnbqkcbnr/ppppppppp/9/9/9/9/9/PPPPPPPPP/RNBQKCBNR w KQkq - 0 1";

inline char MODERNFEN[] = "rnbqkabnr/ppppppppp/9/9/9/9/9/PPPPPPPPP/RNBAKQBNR w KQkq - 0 1";

inline char GRANDFEN[] = "r8r/1nbqkcabn1/pppppppppp/10/10/10/10/PPPPPPPPPP/1NBQKCABN1/R8R w - - 0 1";

inline char OMEGAFEN[] = "w10w/1crnbqkbnrc1/1pppppppppp1/12/12/12/12/12/12/1PPPPPPPPPP1/1CRNBQKBNRC1/W10W w - - 0 1";

inline char KNIGHTMATEFEN[] = "rmbqkbmr/pppppppp/8/8/8/8/PPPPPPPP/RMBQKBMR w KQkq - 0 1";

inline char FALCONFEN[] = "rnbfqkfbnr/pppppppppp/10/10/10/10/PPPPPPPPPP/RNBFQKFBNR w KQkq - 0 1";

inline char COURIERFEN[] = "rnebmkfwbenr/pppppppppppp/12/12/12/12/PPPPPPPPPPPP/RNEBMKFWBENR w - - 0 1";

inline char GRANDEACEDREXFEN[] = "rlugcakcgulr/12/12/pppppppppppp/12/12/12/12/PPPPPPPPPPPP/12/12/RLUGCAKCGULR w - - 0 1";

inline char XIANGQIFEN[] = "rheakaehr/9/1c5c1/p1p1p1p1p/9/9/P1P1P1P1P/1C5C1/9/RHEAKAEHR w - - 0 1";

inline char JANGGIFEN[] = "rhea1aehr/4k4/1c5c1/p1p1p1p1p/9/9/P1P1P1P1P/1C5C1/4K4/RHEA1AEHR w";

inline char SHOGIFEN[] = "lnsgkgsnl/1r5b1/ppppppppp/9/9/9/PPPPPPPPP/1B5R1/LNSGKGSNL b - 1";

inline char MICROSHOGIFEN[] = "kbgs/p3/4/3P/SGBK b - 1";

inline char KYOTOSHOGIFEN[] = "pgkst/5/5/5/TSKGP b - 1";

inline char MINISHOGIFEN[] = "rbsgk/4p/5/P4/KGSBR b - 1";

inline char JUDKINSHOGIFEN[] = "rbnsgk/5p/6/6/P5/KGSNBR b - 1";

inline char WHALESHOGIFEN[] = "bnpwgh/dddddd/6/6/DDDDDD/HGWPNB w";

inline char TORISHOGIFEN[] = "rpckcpl/3f3/sssssss/2s1S2/SSSSSSS/3F3/LPCKCPR w";

inline char EUROSHOGIFEN[] = "1nbgkgn1/1r4b1/pppppppp/8/8/PPPPPPPP/1B4R1/1NGKGBN1 w";

inline char YARISHOGIFEN[] = "ynnkbby/7/ppppppp/7/7/7/PPPPPPP/7/YBBKNNY w";

inline char HEIANSHOGIFEN[] = "lnsgkgsnl/9/ppppppppp/9/9/PPPPPPPPP/9/LNSGKGSNL w";

inline char HEIANDAISHOGIFEN[] = "lncwsgkgswcnl/ab2f1m1f2ba/ppppppppppppp/6i6/13/13/13/13/13/6I6/PPPPPPPPPPPPP/AB2F1M1F2BA/LNCWSGKGSWCNL w";

inline char WASHOGIFEN[] = "hmlcvkwgudo/1e3s3f1/ppprpppxppp/3p3p3/11/11/11/3P3P3/PPPXPPPRPPP/1F3S3E1/ODUGWKVCLMH w";

inline char CHUSHOGIFEN[] = "lfcsgekgscfl/a1b1txot1b1a/mvrhdqndhrvm/pppppppppppp/3i4i3"
"/12/12/"
"3I4I3/PPPPPPPPPPPP/MVRHDNQDHRVM/A1B1TOXT1B1A/LFCSGKEGSCFL";

inline char DAISHOGIFEN[] = "lyujcsgkgscjuyl/a1z1f1tet1f1z1a/1v1a'1wxnow1a'1v1/rf'mvbhdqdhbvmf'r/"
"ppppppppppppppp/4i5i4/15/15/15/4I5I4/PPPPPPPPPPPPPPP/"
"RF'MVBHDQDHBVMF'R/1V1A'1WONXW1A'1V1/A1Z1F1TET1F1Z1A/LYUJCSGKGSCJUYL";

inline char TENJIKUSHOGIFEN[] = "lyfjcsgekgscjfyl/a1c!c!1txqnot1c!c!1a/s'v'bhdw!d!q'h!d!w!dhbv's'/"
"mvrf!e!b!r!v!q!r!b!e!f!rvm/pppppppppppppppp/4d'6d'4/"
"16/16/16/16/"
"4D'6D'4/PPPPPPPPPPPPPPPP/MVRF!E!B!R!Q!V!R!B!E!F!RVM/"
"S'V'BHDW!D!H!Q'D!W!DHBV'S'/A1C!C!1TONQXT1C!C!1A/LYFJCSGKEGSCJFYL";

inline char DAIDAISHOGIFEN[] = "ly!d~rh~dp'r~kl~qu'hg~t!j'l/am'n!'c~f'x'ogb~gxzi~o!nk'a/1b1e~1a~1sq~s1w!1f~1v1/"
"j~o'g'c'w'ujcp~cjuw'b'h'n'k~/r'mv'a'wn~fo~y'o~fn~wa'v'ml'/ppppppppppppppppp/5m~5m~5/"
"17/17/17/"
"5M~5M~5/PPPPPPPPPPPPPPPPP/L'MV'A'WN~FO~Y'O~FN~WA'V'MR'/K~N'H'B'W'UJCP~CJUW'C'G'O'J~/"
"1V1F~1W!1SQ~S1A~1E~1B1/AK'NO!I~ZXGB~GOX'F'C~N!'M'A/LJ'T!G~HU'QL~KR~P'DH~RD~Y!L";

inline char MAKADAIDAISHOGIFEN[] = "le'ut'jcsga!kg!gscjt'ue'l/a1z1k!1i!ftetfi!1k!1z1a/1o!1a'1l!1wonxw1l!1a'1o!1/"
"u!1y1v'1f's!p!n!r!t!f'1v'1y1u!/rr'mz!vbhdx!qy!dhbvz!ml'r/ppppppppppppppppppp/"
"5i7i5/19/19/19/19/19/5I7I5/PPPPPPPPPPPPPPPPPPP/RL'MZ!VBHDX!QY!DHBVZ!MR'R/"
"U!1Y1V'1F'S!P!N!R!T!F'1V'1Y1U!/1O!1A'1L!1WONXW1L!1A'1O!1/A1Z1K!1I!FTETFI!1K!1Z1A/LE'UT'JCSGA!KG!GSCJT'UE'L";

inline char TAISHOGIFEN[] = "lj~w`f'j'd~rhdqga!e`g!gqdhrd~j'f'w`v~l/az~e!ym'p'by~o'u'sr~p`l~su'o'y~bp'm'ye!z~a/"
"g~h`z'v'zl!t~s~c~tt!r!b~p!s!tc~s~t~l!zv'z'h`g~/w~w!fh'g'k!f!m!x'x~p~xnoq~x~k'm!f!k!c'b'fw!w~/"
"r'u~w'e'ut'jco!i!j!y!ex!j!i!o!cjt'ue'w'k~l'/m~a~e~u!o`mvn~y'i~a'wn!wa'i~y'n~vmo`u!e~a~m~/ppppppppppppppppppppppppp/"
"7i9i7/25/25/25/25/25/25/25/25/25/7I9I7/PPPPPPPPPPPPPPPPPPPPPPPPP/M~A~E~U!O`MVN~Y'I~A'WN!WA'I~Y'N~VMO`U!E~A~M~/"
"L'K~W'E'UT'JCO!I!J!X!EY!J!I!O!CJT'UE'W'U~R'/W~W!FB'C'K!F!M!K'X~Q~ONXP~X~X'M!F!K!G'H'FW!W~/G~H`Z'V'ZL!T~S~C~TS!P!B~R!T!TC~S~T~L!ZV'Z'H`G~/"
"AZ~E!YM'P'BY~O'U'SL~P`R~Y~SU'O'BP'M'YE!Z~A/LV~W`F'J'D~RHDQGA!E`G!GQDHRD~J'F'W`J~L";

inline char KOSHOGIFEN[] = "a't'cfsgnexkoengsfcs'a'/r'h1d1q1tlmut1q1d1hr'/bic'l'bic'l'bjbl'c'ibl'c'ib/"
                           "w1y1y1y1y1y1y1y1y1w/1v1p1p1p1v1p1p1p1v1/ru'azazazau'azazazau'r/9v'9/19/19/19/19/19/9V'9/"
                           "RU'AZAZAZAU'AZAZAZAU'R/1V1P1P1P1V1P1P1P1V1/W1Y1Y1Y1Y1Y1Y1Y1Y1W/BIC'L'BIC'L'BJBL'C'IBL'C'IB/"
                           "R'H1D1Q1TUMLT1Q1D1HR'/A'S'CFSGNEOKXENGSFCT'A'";

inline char SHOSHOGIFEN[] = "lnsgkgsnl/1r2e2b1/ppppppppp/9/9/9/PPPPPPPPP/1B2E2R1/LNSGKGSNL";

inline char SHATRANJFEN[] = "rnbkqbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBKQBNR";

inline char SHATARFEN[] = "rnbjkbnr/ppp1pppp/8/3p4/3P4/8/PPP1PPPP/RNBJKBNR";

inline char MAKRUKFEN[] = "rnsmksnr/8/pppppppp/8/8/PPPPPPPP/8/RNSKMSNR";
