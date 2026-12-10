#include <Novice.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>
#include <thread>
#include <chrono>
#include <Xinput.h>
#include "Controller.h"

const char kWindowTitle[] = "1261_スターズクライシス";

enum SCENE
{
	SCENE_TUTORIAL,
	SCENE_GAME,
};

// 星1つ分の情報
struct SpaceStar {

	float x;           // 星の横方向の座標
	float y;           // 星の縦方向の座標

	float radius;      // 星の大きさ

	int brightness;    // 星の明るさ
};


// 星の層1つ分の情報
struct StarLayer {

	SpaceStar stars[200];  // 星を最大200個まで保存する配列

	int starCount;         // この層にある星の数

	float speed;           // この層の移動速度

	float minRadius;       // 星の最小サイズ
	float maxRadius;       // 星の最大サイズ

	int minBrightness;     // 星の最小明るさ
	int maxBrightness;     // 星の最大明るさ
};

// 砲台データ構造体
struct BoxData
{
	float x;
	float y;
	int width;
	int height;
	unsigned int color;
	int delay;
	int isExist;
};

// ひし形砲台データ構造体
struct Diamond
{
	float x;
	float y;
	float angle;
	float openSize;
	int isExist;
};

// ダッシュ軌道線データ構造体
struct DashLine
{
	float startX;
	float startY;
	float endX;
	float endY;
	int isExist;
};

// 丸い弾構造体
struct BlasterBeam
{
	float x;
	float y;
	float velocityX;
	float velocityY;
	float speed;
	int isShot;

	float trailX[8];
	float trailY[8];
};

// レーザー構造体
struct LaserBeam
{
	float x;
	float y;
	float velocityX;
	float velocityY;
	float length;
	float maxLength;
	int timer;
	int isShot;
	int sparkMade;
	int shakeMade;
};

// 残像データ（プレイヤー・ボス共通）
struct AfterImage
{
	float x;
	float y;
	float startX;
	float startY;
	int life;
	int isExist;
};

// 火花パーティクル構造体
struct Spark
{
	float x;
	float y;
	float velocityX;
	float velocityY;
	int life;
	int isExist;
};

// 仲間を召喚するときの魔法陣
struct MagicCircle
{
	float x;
	float y;
	int life;
	int isExist;
};

// バリアが割れたときに飛び散る破片
struct BarrierShard
{
	float x;
	float y;
	float velocityX;
	float velocityY;
	float angle;
	float spin;
	float size;
	int life;
	int isExist;
};

// 放射状のヒットエフェクト
struct HitBurst
{
	float x;
	float y;
	float radius;
	int life;
	int isExist;
};

// ボスの爆発エフェクト
struct BossExplosion
{
	float x;
	float y;
	float radius;
	int life;
	int isExist;

	int chainMade;
	int generation;
};

// ボスの爆発パーティクル
struct BossExplosionParticle
{
	float x;
	float y;
	float velocityX;
	float velocityY;
	float radius;
	float size;
	int life;
	unsigned int color;
	int isExist;
};

// 爆弾構造体
struct Bomb
{
	float x;
	float y;
	float velocityX;
	float velocityY;
	int timer;
	int life;
	int isExist;
	int exploded;
	int isFalling;
	int isGlitch;
	int isGrowExplosion;   // 1 = 爆発の絵が小さく始まって、だんだん大きくなる（第3形態の突進の爆弾）
	int isHideBody;        // 1 = 爆発する前の黒い丸（膨らむ爆弾）を描かない（召喚された敵の自爆）
};

// グリッチパーティクル構造体
struct GlitchParticle
{
	float x;
	float y;
	float velocityX;
	float velocityY;
	int width;
	int height;
	int life;
	unsigned int color;
	int isExist;
};

// ステージの敵データ構造体（赤＝野生、青＝仲間）
struct StageEnemy
{
	float x;
	float y;
	float velocityX;
	float velocityY;
	int wanderTimer;
	int flash;
	int shootTimer;
	int isAlly;
	int isExist;
	int isSummonedAlly;   // 1 = 四角で召喚した仲間（極太レーザーを撃つときに消費される）
};

// 集めちゃダメな敵の構造体（呼びかけに触れると爆発する）
struct BadEnemy
{
	float x;
	float y;
	float velocityX;
	float velocityY;
	int wanderTimer;
	int isCollected;   // 1 = 呼びかけで集めてしまった（群れについてくる）
	int bombTimer;     // 集めてから爆発するまでのフレーム数
	int isExist;
};

// 小さな爆発エフェクトの構造体
struct SmallExplosion
{
	float x;
	float y;
	float scale;
	int life;
	int isExist;
};

// 仲間の弾構造体
struct AllyBullet
{
	float x;
	float y;
	float velocityX;
	float velocityY;
	int isExist;
};

// ボスの分身
struct BossClone
{
	float x;
	float y;
	float velocityX;
	float velocityY;
	int isExist;
};

// ボスが召喚する敵（赤）
struct SummonEnemy
{
	float x;
	float y;
	float velocityX;
	float velocityY;
	int life;
	int isExist;
};

// 操作反転のもや
struct FogCloud
{
	float x;
	float y;
	float velocityX;
	float velocityY;
	int life;
	int isExist;
};

// ボスに与えたダメージの数字
struct DamagePopup
{
	float x;
	float y;
	int value;
	int life;
	int isExist;
};

// 極太レーザーの溜めで、消費された仲間が粒子になって集まっていく
struct MegaGatherParticle
{
	float startX;
	float startY;
	float swirl;       // 渦を巻くときの曲がり具合（正負で向きが変わる）
	int timer;         // 負の間は出発前（仲間の場所で待つ）
	int duration;      // 集まりきるまでのフレーム数
	int isExist;
};

// 残像の共通描画処理
void DrawAfterImage(float x, float y, float radius, int life, int maxLife, unsigned int baseColor)
{
	float ratio = (float)life / (float)maxLife;

	// 時間が経つほど小さくする
	int size = (int)(radius * (0.5f + ratio * 0.5f));

	// 時間が経つほど薄くする
	unsigned int alpha = (unsigned int)(ratio * 90.0f);

	unsigned int color = (alpha << 24) | baseColor;

	Novice::DrawEllipse(
		(int)x,
		(int)y,
		size,
		size,
		0.0f,
		color,
		kFillModeSolid
	);
}

// ボタンとゲームクリア用の5x7ドット文字（S, T, A, R, G, M, E, C, L, P, Y, U, I, O）。1行が1文字で、1行ぶんの5ビットが横の点のON/OFF
static const unsigned char kPixelFont[14][7] = {
	{ 0x0F, 0x10, 0x10, 0x0E, 0x01, 0x01, 0x1E },   // S
	{ 0x1F, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04 },   // T
	{ 0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11 },   // A
	{ 0x1E, 0x11, 0x11, 0x1E, 0x14, 0x12, 0x11 },   // R
	{ 0x0E, 0x11, 0x10, 0x17, 0x11, 0x11, 0x0F },   // G
	{ 0x11, 0x1B, 0x15, 0x15, 0x11, 0x11, 0x11 },   // M
	{ 0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F },   // E
	{ 0x0E, 0x11, 0x10, 0x10, 0x10, 0x11, 0x0E },   // C
	{ 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1F },   // L
	{ 0x1E, 0x11, 0x11, 0x1E, 0x10, 0x10, 0x10 },   // P
	{ 0x11, 0x11, 0x0A, 0x04, 0x04, 0x04, 0x04 },   // Y
	{ 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E },   // U
	{ 0x0E, 0x04, 0x04, 0x04, 0x04, 0x04, 0x0E },   // I
	{ 0x0E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E },   // O
};

// 星空の画面サイズ
const int kStarScreenWidth = 2000;
const int kStarScreenHeight = 1180;


// 星空の層を3つ用意する
StarLayer starLayers[3];

// 星をランダムな位置に配置する関数
void InitializeStarLayer(
	StarLayer& layer,
	int starCount,
	float speed,
	float minRadius,
	float maxRadius,
	int minBrightness,
	int maxBrightness
) {

	// この層の星の数を設定する
	layer.starCount = starCount;

	// この層の移動速度を設定する
	layer.speed = speed;

	// 星の大きさの範囲を設定する
	layer.minRadius = minRadius;
	layer.maxRadius = maxRadius;

	// 星の明るさの範囲を設定する
	layer.minBrightness = minBrightness;
	layer.maxBrightness = maxBrightness;


	// 星の数だけ繰り返す
	for (int starIndex = 0; starIndex < layer.starCount; starIndex++) {

		// 星の横位置をランダムに決める
		layer.stars[starIndex].x =
			(float)(rand() % kStarScreenWidth);

		// 星の縦位置をランダムに決める
		layer.stars[starIndex].y =
			(float)(rand() % kStarScreenHeight);


		// 星の大きさをランダムに決める
		layer.stars[starIndex].radius =
			minRadius +
			(float)(rand() % 1236) / 2743.0f * (maxRadius - minRadius);


		// 星の明るさをランダムに決める
		layer.stars[starIndex].brightness =
			minBrightness +
			rand() % (maxBrightness - minBrightness + 1);
	}
}


// 星を中心から外側に移動させる関数
void UpdateStarLayer(StarLayer& layer) {

	// 星空の中心
	const float centerX = 960.0f;
	const float centerY = 590.0f;

	// 星を1つずつ更新
	for (int starIndex = 0; starIndex < layer.starCount; starIndex++) {

		// 中心から星までの距離を計算

		float dx = layer.stars[starIndex].x - centerX;
		float dy = layer.stars[starIndex].y - centerY;

		// 中心からの距離
		float distance = sqrtf(dx * dx + dy * dy);

		// 中心から外側に向かう方向を計算
		if (distance > 0.0f) {

			dx /= distance;
			dy /= distance;

		}

		float speed = layer.speed * 0.25f;

		layer.stars[starIndex].x += dx * speed;
		layer.stars[starIndex].y += dy * speed;

		// 中心から画面外までの距離を超えたら
		if (distance > 1150.0f) {

			// ランダムな方向を決める
			float angle = (float)(rand() % 6283) / 1000.0f;

			// 中心付近に戻す
			float startRadius = (float)(rand() % 100);

			layer.stars[starIndex].x =
				centerX + cosf(angle) * startRadius;

			layer.stars[starIndex].y =
				centerY + sinf(angle) * startRadius;
		}
	}
}


// 星を描画する関数
void DrawStarLayer(StarLayer& layer) {

	// この層にある星を1つずつ描画する
	for (int starIndex = 0; starIndex < layer.starCount; starIndex++) {

		// 星の明るさを取得する
		int brightness = layer.stars[starIndex].brightness;

		// RGBそれぞれに同じ明るさを設定する
		unsigned int starColor =
			(brightness << 24) |
			(brightness << 16) |
			(brightness << 8) |
			0xFF;


		// 星を円として描画する
		Novice::DrawEllipse(
			(int)layer.stars[starIndex].x,       // 星のX座標
			(int)layer.stars[starIndex].y,       // 星のY座標
			(int)layer.stars[starIndex].radius,  // 横方向の半径
			(int)layer.stars[starIndex].radius,  // 縦方向の半径
			0.0f,                                // 回転角度
			starColor,                           // 星の色
			kFillModeSolid                       // 塗りつぶし
		);
	}
}

// Windowsアプリでのエントリーポイント
int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int) {

	// ライブラリの初期化
	Novice::Initialize(kWindowTitle, 1920, 1180);

	Controller::Initialize();

	// time(NULL)現在の時刻を取得する　(unsigned int)数値の型を変換する　srand()ランダム数値の初期設定をする
	srand((unsigned int)time(NULL));

	// =================================
	// 星空の初期設定
	// =================================


	// 0番目：遠くの星
	InitializeStarLayer(
		starLayers[0],
		180,     // 星の数
		0.2f,    // 移動速度
		1.0f,    // 最小サイズ
		1.5f,    // 最大サイズ
		40,      // 最小明るさ
		100      // 最大明るさ
	);


	// 1番目：中間の星
	InitializeStarLayer(
		starLayers[1],
		100,     // 星の数
		0.6f,    // 移動速度
		1.0f,    // 最小サイズ
		2.0f,    // 最大サイズ
		100,     // 最小明るさ
		180      // 最大明るさ
	);


	// 2番目：近くの星
	InitializeStarLayer(
		starLayers[2],
		50,      // 星の数
		1.0f,    // 移動速度
		3.0f,    // 最小サイズ
		4.0f,    // 最大サイズ
		170,     // 最小明るさ
		255      // 最大明るさ
	);

	// キー入力結果を受け取る箱
	char keys[256] = { 0 };
	char preKeys[256] = { 0 };

	int bokasiTexture = Novice::LoadTexture("./Resources/bokasi.png");
	int bokasi2Texture = Novice::LoadTexture("./Resources/bokasi2.png");
	int hosiTexture = Novice::LoadTexture("./Resources/hikarin.png");
	int bakuhatuTexture = Novice::LoadTexture("./Resources/bakuhatu.png");
	int enTexture = Novice::LoadTexture("./Resources/en.png");
	int namiTexture = Novice::LoadTexture("./Resources/nami.png");

	// チュートリアル用コントローラー画像
	int controllerTexture = Novice::LoadTexture("./Resources/tyu1.png");
	int controllerTexture1 = Novice::LoadTexture("./Resources/tyu2.png");
	int controllerTexture2 = Novice::LoadTexture("./Resources/tyu3.png");

	// チュートリアル文字
	int moji1 = Novice::LoadTexture("./Resources/tyumoji1.png");
	int moji2 = Novice::LoadTexture("./Resources/tyumoji2.png");
	int moji22 = Novice::LoadTexture("./Resources/tyumoji22.png");
	int moji3 = Novice::LoadTexture("./Resources/tyumoji3.png");
	int moji4 = Novice::LoadTexture("./Resources/tyumoji4.png");

	// ダメージの数字の画像（0〜9）
	int count0Texture = Novice::LoadTexture("./Resources/count0.png");
	int count1Texture = Novice::LoadTexture("./Resources/count1.png");
	int count2Texture = Novice::LoadTexture("./Resources/count2.png");
	int count3Texture = Novice::LoadTexture("./Resources/count3.png");
	int count4Texture = Novice::LoadTexture("./Resources/count4.png");
	int count5Texture = Novice::LoadTexture("./Resources/count5.png");
	int count6Texture = Novice::LoadTexture("./Resources/count6.png");
	int count7Texture = Novice::LoadTexture("./Resources/count7.png");
	int count8Texture = Novice::LoadTexture("./Resources/count8.png");
	int count9Texture = Novice::LoadTexture("./Resources/count9.png");
	int backgroundTexture = Novice::LoadTexture("./Resources/background.png");

	// 第2形態ボスのIdleアニメーション
	int bossIdleTexture = Novice::LoadTexture("./Resources/boss1.png");

	int bossLeftTexture = Novice::LoadTexture("./Resources/bossLeft.png");

	int bossRightTexture = Novice::LoadTexture("./Resources/bossRight.png");

	// 第2形態ボスの突進アニメーション（128×128が8コマ。最後のコマになったら突進）
	int bossChargeTexture = Novice::LoadTexture("./Resources/tossin.png");
	int bossChargeWarnMax = 0;   // 今回の突進準備の長さ（アニメを時間に合わせるため）

	// 第2形態のひっかき攻撃（128×128が7コマ。binta.png は手が左、binta2.png は左右反転で手が右）
	int bossSlapTexture = Novice::LoadTexture("./Resources/binta.png");
	int bossSlapFlipTexture = Novice::LoadTexture("./Resources/binta2.png");

	// 第3形態のボスの後ろにつける画像（192×192が4コマ）
	int bossBackTexture = Novice::LoadTexture("./Resources/kakuse.png");

	// 第2・第3形態の召喚（爆発する敵を出す）とレーザーの画像（どちらも128×128が3コマ）
	int bossSummonTexture = Novice::LoadTexture("./Resources/syoukan.png");
	int bossLaserTexture = Novice::LoadTexture("./Resources/bossreza.png");
	int bossActionAnimTimer = 0;                 // 召喚・レーザー中の絵を切り替えるためのカウント
	const int kBossActionAnimStep = 8;           // 何フレームごとに次のコマへ進むか
	const float kBossSpriteScaleX = 1.92f;       // ボスの絵の拡大率（待機の絵と同じ大きさ）
	const float kBossSpriteScaleY = 2.0f;
	const float kBossSummonHandLeftX = 17.5f;    // syoukan.png の左の紫の玉の中心（コマの中の位置）
	const float kBossSummonHandRightX = 109.5f;  // 右の紫の玉の中心
	const float kBossSummonHandY = 102.5f;
	int bossSlapStage = 0;       // 0:3枚目で構える 1:超高速で近づく 2:ひっかく
	int bossSlapFrame = 0;       // 今の段階の経過フレーム
	int bossSlapHit = 0;         // 今回のひっかきがもう当たったか
	int bintaSound = Novice::LoadAudio("./Resources/binta.mp3");   // ひっかきがプレイヤーに当たったときの音
	int bossSlapSideLeft = 1;    // 1 = 手が左側（プレイヤーが左にいる） 0 = 手が右側
	const int kSlapWindupFrames = 20;       // 3枚目で止まって構える長さ
	const float kSlapDashSpeed = 70.0f;     // 近づく速さ（1フレームに進む量）
	const int kSlapDashMaxFrames = 45;      // 近づくのにかける最長フレーム
	const float kSlapStopOffsetX = 100.0f;  // 止まる位置：プレイヤーから横にこれだけ離れる
	const float kSlapStopOffsetY = 50.0f;   // 止まる位置：プレイヤーよりこれだけ上
	const int kSlapSwingFrames = 30;        // ひっかく動き全体の長さ（4〜7枚目）
	const float kSlapDrawLeft = 123.0f;     // 絵を描くときの、ボスの中心から左端までの距離
	const float kSlapDrawTop = 128.0f;      // 絵を描くときの、ボスの中心から上端までの距離
	const float kSlapScaleX = 1.92f;        // 絵の拡大率（待機の絵と同じ大きさ）
	const float kSlapScaleY = 2.0f;
	// ひっかく動きの、今どのコマか（0〜29フレーム → 4〜7枚目 = 番号3〜6）
	auto getSlapSwingFrame = [](int swingTime) {
		if (swingTime < 8) { return 3; }
		if (swingTime < 14) { return 4; }
		if (swingTime < 20) { return 5; }
		return 6;
		};
	// 手の当たり判定（手が左のとき。コマの中のピクセル位置 左・右・上・下）。当たらないコマは 0
	const float kSlapHandRect[7][4] = {
		{ 0, 0, 0, 0 },{ 0, 0, 0, 0 },{ 0, 0, 0, 0 },
		{ 0, 0, 0, 0 },          // 4枚目：足が動くだけ
		{ 0, 26, 64, 102 },      // 5枚目：手が上がる
		{ 0, 20, 62, 114 },      // 6枚目：手が下がり始める
		{ 0, 46, 62, 126 }       // 7枚目：赤い爪でひっかく
	};

	int bossIdleAnimationTimer = 0;
	int bossIdleAnimationFrame = 0;
	// 敵（ボスが召喚してくるエネミー）の連番画像
	int bombTexture = Novice::LoadTexture("./Resources/bomb.png");
	// 敵が爆発する前に膨らむ画像（ボム兵みたいなもの）の連番画像
	int explsionTexture = Novice::LoadTexture("./Resources/explosion.png");
	// プレイヤーの後ろについてくる仲間（子）の画像（64×64）
	int allyTexture = Novice::LoadTexture("./Resources/ally.png");
	// タイトルの文字（1920×600が10コマ、横5×縦2に並んだ連番画像）
	int titleLogoTexture = Novice::LoadTexture("./Resources/title_1.png");
	// スタートボタンの下に出す「PRESS ENTER OR A」の画像（1160×128）
	int pressTexture = Novice::LoadTexture("./Resources/press.png");
	// やられたときに出す「GAME OVER」の画像（640×128）
	int gameOverTexture = Novice::LoadTexture("./Resources/gameOverFont.png");
	// 左上に出す「味方の数」の文字の画像（128×32）
	int mojiTexture = Novice::LoadTexture("./Resources/moji.png");
	// 第3形態の背景の大きな目の、中の目（黒目）の画像（250×250）
	int redEyeTexture = Novice::LoadTexture("./Resources/redeyes.png");
	int blueEyeTexture = Novice::LoadTexture("./Resources/blueeyes.png");
	int lrisTexture = Novice::LoadTexture("./Resources/lris.png");

	// 左上の「味方の数」の下に出す、攻撃の切り替えの案内の画像（285x22）
	int laserHintTexture = Novice::LoadTexture("./Resources/laserhint.png");

	// 第3形態に入る前に出す説明画像（256×128が5枚。setumei1.png 〜 setumei5.png）
	const int kSetumeiPageCount = 5;
	int setumeiTextures[kSetumeiPageCount] = {
		Novice::LoadTexture("./Resources/setumei1.png"),
		Novice::LoadTexture("./Resources/setumei2.png"),
		Novice::LoadTexture("./Resources/setumei3.png"),
		Novice::LoadTexture("./Resources/setumei4.png"),
		Novice::LoadTexture("./Resources/setumei5.png"),
	};
	int setumeiPage = 0;     // 0 = 出していない、1〜5 = 今のページ
	int setumeiWait = 0;     // 出た直後に、押しっぱなしで飛ばされないための待ち時間
	int setumeiClosing = 0;  // 1 = 最後のページを閉じたところ（次のフレームからゲームに戻る。閉じるボタンでダッシュしないため）
	int setumeiTimer = 0;    // 「次へ」の矢印を点滅させるための時間

	// 背景の大きな目の、中の目の種類（どれも250×250）。0番目は、最初に目が開いたときの目
	const int kEyeTextureCount = 3;
	int eyeTextures[kEyeTextureCount] = { lrisTexture, redEyeTexture, blueEyeTexture };
	int countTextures[10] = { count0Texture, count1Texture, count2Texture, count3Texture, count4Texture, count5Texture, count6Texture, count7Texture, count8Texture, count9Texture };

	// 第1形態のボスの画像（60×60）
	int boss1Texture = Novice::LoadTexture("./Resources/enemy.png");

	int bossBgm = Novice::LoadAudio("./Resources/dopa3.wav");
	int bossBgmVoice = -1;   // 再生中のBGMのハンドル（SHIFTスキップで止めるために保存）
	int bossBgm3 = Novice::LoadAudio("./Resources/saigonobosu.mp3");   // 第3形態の音楽
	int bossBgm3Voice = -1;                                            // 第3形態の音楽の再生ハンドル
	int bossBgmFadeTimer = 0;                                          // 第2形態の音楽を小さくしている残りフレーム（0 = 小さくしていない）
	const int kBossBgmFadeFrames = 60;                                 // 第2形態の音楽が消えるまでの長さ

	int nagarezaVoice = -1;   // 長いレーザー音の再生ハンドル
	int reza = Novice::LoadAudio("./Resources/bi-mu.mp3");
	int nagareza = Novice::LoadAudio("./Resources/nagareza.mp3");
	int tame = Novice::LoadAudio("./Resources/tame.mp3");        // 極太レーザーの溜め中の音
	int megaBeam = Novice::LoadAudio("./Resources/10bi-mu.mp3"); // 極太レーザーを撃つときの音
	int tameVoice = -1;
	int megaBeamVoice = -1;

	int bombBlastSound = Novice::LoadAudio("./Resources/bosusannbakuhatu.mp3");   // 突進で落とす爆弾と、召喚された敵の爆発音
	int bombSoundCooldown = 0;                                         // 爆発音が重なりすぎないようにする間隔（フレーム）
	int suckBlastSound = Novice::LoadAudio("./Resources/bakuhatu.mp3");   // 第3形態の吸い込みの最後の爆発音
	int clearSound = Novice::LoadAudio("./Resources/clear.mp3");   // 第3形態が上から出てくるときの音

	// コントローラーアニメーション
	int controllerAnimationTimer = 0;
	int controllerAnimationFrame = 0;

	// 弾切り替え用コントローラーアニメーション
	int switchControllerTimer = 0;
	int switchControllerFrame = 0;

	// チュートリアル移動達成フラグ
	int tutorialMoveUp = 0;
	int tutorialMoveDown = 0;
	int tutorialMoveLeft = 0;
	int tutorialMoveRight = 0;

	int tutorialDashComplete = 0;

	// チュートリアルで仲間を獲得したか
	int tutorialAllyAcquired = 0;

	// チュートリアルの進行段階
// 0 = 移動練習
// 1 = ダッシュ練習
	int tutorialStep = 0;

	// チュートリアル用ダッシュ
	int tutorialDashTimer = 0;

	// ダッシュ後の硬直タイマー
	int tutorialDashStunTimer = 0;


	float tutorialDashStartX = 0.0f;
	float tutorialDashStartY = 0.0f;

	float tutorialDashTargetX = 0.0f;
	float tutorialDashTargetY = 0.0f;

	// チュートリアルで何回ダッシュしたか
	int tutorialDashCount = 0;

	// 四角形の中心座標
	float tutorialSquareCenterX = 0.0f;
	float tutorialSquareCenterY = 0.0f;

	// 弾の発射管理
	int tutorialAttackTimer = 0;
	int tutorialShotIndex = 0;


	// ダッシュ用コントローラーアニメーション
	int dashControllerFrame = 0;
	int dashControllerTimer = 0;

	// 爆発画像の拡大率
	const float kExplosionScale = 2.5f;
	// ボスのデータ
	float bossX = 960.0f;
	float bossY = 295.0f;
	float bossRadius = 90.0f;
	float bossSpeedX = 6.0f;
	int bossTrailTimer = 0;

	// ボスのシールド
	const int kBossShieldMax = 1800;
	int bossShield = kBossShieldMax;

	// ボスの形態（1:第1形態 2:第2形態）
	int bossPhase = 1;

	// 第2形態を倒したあとの演出（0:なし 1:第2形態が画面外へ 2:第3形態が上から出てくる）
	int bossIntroStage = 0;
	int bossIntroTimer = 0;
	float bossExitSpeedY = 0.0f;
	const int kBossEnterFrames = 180;           // 第3形態がゆっくり降りてくるまでの長さ

	// 第1形態の登場演出（PLAYボタンで始めたとき。しばらく何も起きない → ワープが開く → ボスが出てくる → ワープが閉じる）
	int bossWarpTimer = 0;                      // 0 = 演出していない
	const int kBossWarpWaitFrames = 120;        // 何も起きない時間（2秒）
	const int kBossWarpOpenFrames = 60;         // ワープが開く長さ
	const int kBossWarpEmergeFrames = 70;       // ボスが出てくる長さ
	const int kBossWarpCloseFrames = 45;        // ワープが閉じる長さ
	const int kBossWarpTotalFrames = kBossWarpWaitFrames + kBossWarpOpenFrames + kBossWarpEmergeFrames + kBossWarpCloseFrames;
	const float kBossWarpRadius = 210.0f;       // ワープの大きさ（半径）
	const float kBossEnterStartY = -300.0f;     // 第3形態が出てくる前の位置（画面の上の外）
	const float kBossHomeY = 295.0f;            // ボスがいつもいる高さ

	// 1 = ボスが無敵（回転レーザー中。シールドが減らない）
	int bossIsInvincible = 0;

	// 形態ごとのシールドの量（ゲージの割合の計算に使う）
	const int kBossShieldMax2 = kBossShieldMax + 500;   // 第2形態
	const int kBossShieldMax3 = 3000;                   // 第3形態（第2形態より多い）
	int bossShieldMax = kBossShieldMax;                 // 今の形態の最大シールド

	// 第3形態のバリア（プレイヤーの弾だけが壊せる）
	const int kBossBarrierMax = 600;                     // バリアの耐久値（第3形態）
	const float kBossBarrierExtraRadius = 50.0f;         // ボスの体よりどれだけ外側までバリアがあるか
	int bossBarrier = 0;
	int bossBarrierBreakTimer = 0;                       // バリアが壊れたときの演出

	// バリアは、弾が当たったときだけ見える
	int barrierHitTimer = 0;                             // 残りの表示フレーム数
	const int kBarrierShowFrames = 45;                   // 当たってから見えている長さ

	// バリアが割れたときの破片
	const int kMaxBarrierShards = 40;
	const int kBarrierShardLife = 45;
	BarrierShard barrierShards[kMaxBarrierShards] = {};

	// 回転レーザー（シールドが半分以下になったら、各形態で1回だけ使う）
	int bossRotLaserUsed = 0;              // 今の形態でもう使ったか
	int bossRotLaserTimer = 0;
	float bossRotLaserAngle = 0.0f;        // 1本目のレーザーの向き（2本目は反対側）
	float bossRotLaserDir = 1.0f;          // 回る向き（1:時計回り、-1:反時計回り）
	int bossRotLaserHit = 0;               // 1 = この攻撃でプレイヤーに当たった
	const int kRotLaserWarningFrames = 90;   // 溜め＋予告線が出ている時間
	const int kRotLaserFireFrames = 120;     // レーザーが回っている時間（半周）
	const float kRotLaserWidth = 110.0f;     // レーザーの太さ（極太）
	const float kRotLaserLength = 2600.0f;   // レーザーの長さ（画面の外まで届く）
	const float kRotLaserCenterX = 960.0f;   // レーザー中にボスがいる位置（画面のまん中）
	const float kRotLaserCenterY = 590.0f;

	// 第2・第3形態の大技（十字レーザー・バリア爆発・全画面ビーム）の共通
	int bossCrossUsed = 0;                 // 第2形態：十字レーザーを使ったか
	int bossBlastUsed = 0;                 // 第3形態：バリア爆発を使ったか（シールド2/3以下）
	int bossBeamUsed = 0;                  // 第3形態：全画面ビームを使ったか（シールド1/3以下）
	int bossBigTimer = 0;                  // 大技のタイマー
	int bossBigHit = 0;                    // 1 = この攻撃でプレイヤーに当たった
	const int kBigChargeFrames = 90;       // 溜めの長さ

	// 十字レーザー
	const float kCrossLaserWidth = 90.0f;  // レーザーの太さ
	const int kCrossWarnFrames = 60;       // 予告の長さ
	const int kCrossFireFrames = 60;       // レーザーが出ている長さ
	const float kCrossRotateSpeed = 0.012f; // 3回目（8本）が1フレームで回る角度（レーザーが出てから回り始める。右回り）
	const int kCrossRotateFireFrames = 120; // 3回目（回転するレーザー）が出ている長さ（1・2回目より長い）
	const int kCrossTotalFrames = 2 * (kCrossWarnFrames + kCrossFireFrames) + kCrossWarnFrames + kCrossRotateFireFrames;   // 十字レーザー全体の長さ（溜めは除く）

	// バリア爆発（すき間のある衝撃の輪が何重にも広がる）
	const int kBlastRings = 4;
	const int kBlastRingInterval = 30;     // 輪を出す間隔
	const float kBlastRingSpeed = 10.0f;   // 輪が広がる速さ
	const float kBlastRingThickness = 36.0f;
	const float kBlastGapHalf = 0.6f;      // すき間の広さ（片側のラジアン）
	float blastGapAngle[kBlastRings] = {};
	int blastRingHit[kBlastRings] = {};

	// 全画面ビーム（画面の下の左か右の安全地帯以外すべて）
	const int kFullBeamChargeFrames = 150;
	const int kFullBeamFireFrames = 40;
	const float kFullBeamSafeW = 420.0f;
	const float kFullBeamSafeH = 320.0f;
	int fullBeamSafeSide = 0;              // 0:左下 1:右下

	// 反射レーザー（第3形態の大技。画面の端で何度も跳ね返る）
	int bossReflectUsed = 0;
	const int kReflectBounces = 3;               // 跳ね返る回数
	const int kReflectWarnFrames = 60;           // 予告の長さ
	const int kReflectFireFrames = 30;           // レーザーが出ている長さ
	const float kReflectLaserWidth = 44.0f;      // レーザーの太さ（細め）
	const int kReflectWaves = 5;                   // レーザーを出す回数
	const int kReflectMaxBeams = 12;               // 1回で出るレーザーの最大本数
	float reflectAngle[kReflectMaxBeams] = {};     // 1回の攻撃で出るレーザーの向き（ランダム）
	int reflectActiveCount = 0;                    // 今の回で出すレーザーの本数

	// 1 にすると、前の第3形態の大技（バリア爆発・全画面ビーム）に戻る
	const int kPhase3OldBigAttack = 0;

	// シールドブレイク
	int bossShieldBreakTimer = 0;


	// シールド破壊エフェクト
	int shieldBreakEffectTimer = 0;
	const int kShieldBreakEffectMax = 60;

	// 第1形態から第2形態へ切り替わるときの点滅演出
	int bossPhaseTransitionActive = 0;
	int bossPhaseTransitionTimer = 0;
	int bossPhaseTransitionCounter = 0;
	int bossPhaseTransitionInterval = 24;
	int bossTransitionVisualPhase = 1;
	float bossTransitionDirection = 1.0f;
	const int kBossPhaseTransitionFrames = 180;
	const int kBossPhaseTransitionMinInterval = 3;

	// スローモーション演出
	float gameSpeed = 1.0f;
	int slowMotionTimer = 0;

	const int kSlowMotionMax = 30;

	// 第3形態を倒したあとの演出（スローモーション＋パーティクル）
	int bossDeathTimer = 0;                      // 演出の経過フレーム（0 = 演出していない）
	const int kBossDeathSlowFrames = 100;        // スローモーションで進める長さ（演出の中のフレーム数）
	const int kBossDeathFlashFrames = 20;        // 最後の大爆発の白いフラッシュの長さ
	const int kBossDeathFrames = 240;            // 演出全体の長さ（このあとタイトルに戻る）
	const float kBossDeathSlowRate = 0.35f;      // スローモーションの速さ（1.0で通常の速さ）
	float bossDeathSlowCounter = 0.0f;

	// ダメージの数字の設定（count0.png〜count9.png）
	const int kCountImageW = 64;                 // 数字1文字の画像の横幅（画像の大きさに合わせて変える）
	const int kCountImageH = 64;                 // 数字1文字の画像の高さ
	const float kCountDrawScale = 1.0f;          // 数字を描く大きさ（1.0 = 画像のまま）
	const float kCountDigitSpacing = 0.5f;       // 数字どうしの間隔（1.0 = 画像の横幅ぶん離す。小さいほど詰まる）
	const int kMaxDamagePopups = 32;
	const int kDamagePopupLife = 45;             // 数字が出ている長さ
	const int kLaserPopupValue = 20;             // レーザーが当たったときに出す数字（表記だけで、実際のダメージとは別）
	const int kBeamPopupValue = 10;              // 弾が当たったときに出す数字
	const int kAllyPopupValue = 5;               // 仲間の弾が当たったときに出す数字
	const int kMegaPopupValue = 50;              // 極太レーザーが当たっているときに出す数字
	const int kMegaPopupInterval = 10;           // 極太レーザーは毎フレーム当たるので、この間隔で出す
	DamagePopup damagePopups[kMaxDamagePopups] = {};
	// ダメージの数字を1つ出す（ボスの上あたりに、少しずらして出す）
	auto spawnDamagePopup = [&](int popupValue) {

		for (int popupSpawnIndex = 0; popupSpawnIndex < kMaxDamagePopups; popupSpawnIndex++) {

			if (!damagePopups[popupSpawnIndex].isExist) {

				damagePopups[popupSpawnIndex].x = bossX + (float)(rand() % 121 - 60);
				damagePopups[popupSpawnIndex].y = bossY - bossRadius - 10.0f + (float)(rand() % 41 - 20);
				damagePopups[popupSpawnIndex].value = (popupValue > 9999) ? 9999 : popupValue;
				damagePopups[popupSpawnIndex].life = kDamagePopupLife;
				damagePopups[popupSpawnIndex].isExist = 1;
				return;
			}
		}
		};

	// ボスのシールドを減らす（弾・レーザーが当たったときに使う）
	const int kBeamDamage = 5;     // 弾(ブラスターの弾)が当たったときのダメージ
	const int kLaserDamage = 10;   // レーザーが当たったときのダメージ
	// canBreakBarrier : 1 = プレイヤーの弾（バリアを壊せる）、0 = レーザーなど（バリアに防がれる）
	// popupValue : ボスの上に出す数字（0 = 出さない）
	auto damageBossShield = [&](int damage, int canBreakBarrier, int popupValue) {

		// 無敵中はダメージを受けない
		if (bossIsInvincible) {
			return;
		}

		// バリアが張ってあるときは、シールドには届かない
		if (bossBarrier > 0) {

			if (canBreakBarrier) {
				bossBarrier -= damage;

				if (bossBarrier <= 0) {
					bossBarrier = 0;
					bossBarrierBreakTimer = 30;
				}
			}

			return;
		}

		if (bossShield > 0) {

			// シールドが減ったときだけ、ダメージの数字を出す
			if (popupValue > 0) {
				spawnDamagePopup(popupValue);
			}

			bossShield -= damage;

			if (bossShield <= 0) {
				bossShield = 0;
				bossShieldBreakTimer = 120;

				// シールド破壊演出を開始
				shieldBreakEffectTimer = kShieldBreakEffectMax;

				// 第1形態を倒したら、攻撃を止めて第2形態への切り替え演出を準備
				if (bossPhase == 1) {
					bossPhaseTransitionActive = 1;
					bossPhaseTransitionTimer = 0;
					bossPhaseTransitionCounter = 0;
					bossPhaseTransitionInterval = 24;
					bossTransitionVisualPhase = 1;
					bossTransitionDirection = (bossSpeedX >= 0.0f) ? 1.0f : -1.0f;
				}

				// スローモーション開始
				gameSpeed = 0.3f;
				slowMotionTimer = kSlowMotionMax;

				// 第3形態が倒されたら、倒した演出を始める
				if (bossPhase == 3 && bossDeathTimer == 0) {
					bossDeathTimer = 1;
					bossDeathSlowCounter = 0.0f;
				}
			}
		}
		};

	// boss
	int bossState = 0;
	int bossAttackTimer = 180;
	float bossAuraRadius = 0.0f;
	float bossAuraAlpha = 0.0f;
	float bossChargeVelocityX = 0.0f;
	float bossChargeVelocityY = 0.0f;
	float bossRotationAngle = 0.0f;
	int bossSpinTimer = 0;
	int ufoMoveTimer = 0;               // UFOのふわふわ用
	float bossSweepDirection = 1.0f;    // 爆撃で進む向き（1:右へ、-1:左へ）

	int bossPatternIndex = -1;     // 今の（直前の）攻撃（0:通常突進 1:分身突進 2:召喚、-1:まだ攻撃していない）
	int bossAfterBigAttack = 0;                 // 1 = 大技が終わった直後（次の待機を長くする）
	const int kBossBigRestFrames = 240;         // 大技のあとに足す休み（60フレーム＝約1秒）
	const int kBossMoveStartFrames = 60;        // 攻撃の何フレーム前から動き出すか（それより前は休み）

	// 連続突進（第2・第3形態）
	int bossChainLeft = 0;                      // 連続突進で、あと何回突進するか

	// 縦レーザーの雨（第3形態）：画面を縦のレーンに分けて、予告のあとレーンごとにレーザーが落ちる
	const int kRainColumns = 12;                // レーンの数
	const float kRainColumnWidth = 1920.0f / (float)kRainColumns;   // 1レーンの幅
	const int kRainWaves = 3;                   // 何回落とすか
	const int kRainChargeFrames = 40;           // 最初の溜め
	const int kRainWarnFrames = 50;             // 予告の長さ
	const int kRainFireFrames = 20;             // レーザーが出ている長さ
	const int kRainGapFrames = 10;              // 次の波までの間
	int bossRainTimer = 0;
	int bossRainStage = 0;                      // 0:溜め 1:予告 2:発射 3:間
	int bossRainFrame = 0;                      // その波の何フレーム目か
	int rainLaneOn[kRainColumns] = {};          // 1 = そのレーンにレーザーが落ちる

	// 吸い込み＋爆発（第3形態）：ボスがプレイヤーを引き寄せて、そのあとボスのまわりが爆発する
	const int kSuckChargeFrames = 40;           // 最初の溜め
	const int kSuckPullFrames = 140;            // 引き寄せている長さ
	const int kSuckWarnFrames = 45;             // 引き寄せの最後の、爆発の範囲の予告の長さ
	const int kSuckBlastFrames = 24;            // 爆発の長さ
	const int kSuckBlastHitFrames = 8;          // 爆発のうち、当たり判定がある最初のフレーム数
	const float kSuckBlastRadius = 450.0f;      // 爆発の範囲（半径）
	const float kSuckPullMin = 6.0f;            // 引き寄せる強さ（最初）
	const float kSuckPullMax = 11.0f;           // 引き寄せる強さ（最後）。プレイヤーの速さ(12)より弱いので、逃げれば逃げられる
	int bossSuckTimer = 0;
	int bossSuckStage = 0;                      // 0:溜め 1:引き寄せ 2:爆発
	int bossSuckFrame = 0;                      // その段階の何フレーム目か

	// スナイプ（第3形態）：線でプレイヤーを狙って、ロックオンしたらレーザーを撃つ
	const int kSnipeShots = 3;                  // 何回撃つか
	const int kSnipeChargeFrames = 30;          // 最初の溜め
	const int kSnipeTrackFrames = 50;           // 線がプレイヤーを追いかける長さ（1回目）
	const int kSnipeTrackStep = 8;              // 2回目、3回目は、追いかける長さがこれだけ短くなる
	const int kSnipeLockFrames = 28;            // ロックオン（線が止まる）の長さ。この間に動いて逃げる
	const int kSnipeFireFrames = 12;            // レーザーが出ている長さ
	const int kSnipeGapFrames = 14;             // 次の狙いまでの間
	const float kSnipeBeamHalfWidth = 34.0f;    // レーザーの太さ（半分）
	int bossSnipeStage = 0;                     // 0:溜め 1:追いかける 2:ロックオン 3:発射 4:間
	int bossSnipeFrame = 0;                     // その段階の何フレーム目か
	int bossSnipeShot = 0;                      // 今、何回目か（0から）
	float bossSnipeAngle = 0.0f;                // 狙っている向き
	int bossSnipeHit = 0;                       // 1 = この1回でプレイヤーに当たった

	// 操作反転（第3形態）：ボスが黒いもやを飛ばす。もやに触れると、数秒間、上下左右の操作が逆になる
	const int kFogChargeFrames = 30;            // 最初の溜め
	const int kFogWaves = 3;                    // もやを飛ばす回数
	const int kFogWaveInterval = 45;            // 飛ばす間隔
	const int kFogCount = 7;                    // 1回に飛ばすもやの数（扇形）
	const float kFogSpread = 0.28f;             // 扇形の、もや1個ぶんの角度
	const float kFogSpeed = 5.5f;               // もやの最初の速さ
	const float kFogFriction = 1.0f;            // 毎フレーム、このぶんだけ遅くなる（1.0 = 遅くならない。止まらずに画面の外まで飛んでいく）
	const float kFogRadius = 55.0f;             // もやの大きさ（当たり判定）
	const int kFogLife = 600;                   // もやが残る長さ（10秒。画面の外に出たら、それより前に消える）
	const int kReverseFrames = 300;             // 操作反転が続く長さ（5秒）
	const int kMaxFogs = 60;
	FogCloud fogClouds[kMaxFogs] = {};
	int bossFogTimer = 0;
	int playerReverseTimer = 0;                 // 操作反転の残りフレーム
	float bossSuckTargetX = 960.0f;             // 吸い込みをする場所（今は画面のまん中）
	float bossSuckTargetY = 540.0f;
	int bossIsCloneCharge = 0;     // 1 = 今の突進は分身つき
	int bossCloneBombCount = 0;    // 分身の爆弾を間引く用
	int bossSummonTimer = 0;       // 召喚の間隔用
	int bossSummonCount = 0;       // 今回の召喚で出した数

	// プレイヤーのデータ
	float playerX = 960.0f;
	float playerY = 901.0f;
	float playerRadius = 45.0f;
	float playerAngle = -1.5708f;

	float speed = 12.0f;
	float dashDistance = 300.0f;

	int dashStunTimer = 0;
	const int kDashStunMax = 30;

	const int kDashMoveFrames = 6;
	int dashMoveTimer = 0;

	float dashStartX = 0.0f;
	float dashStartY = 0.0f;
	float dashTargetX = 0.0f;
	float dashTargetY = 0.0f;

	// 残像設定
	const int kMaxPlayerAfterImages = 6;
	const int kMaxBossAfterImages = 12;
	const int kMaxAfterImages = kMaxPlayerAfterImages + kMaxBossAfterImages;

	const int kAfterImageLife = 20;

	AfterImage afterImages[kMaxAfterImages] = {};

	// ボス残像発生タイマー
	int afterImageTimer = 0;

	// 火花パーティクル設定
	const int kMaxSparks = 200;
	Spark sparks[kMaxSparks] = {};

	// 召喚の魔法陣設定
	const int kMaxMagicCircles = 8;
	const int kMagicCircleFrames = 50;           // 魔法陣が出ている時間（フレーム）
	const float kMagicCircleRadius = 120.0f;     // 魔法陣の大きさ（半径）
	MagicCircle magicCircles[kMaxMagicCircles] = {};

	auto drawMagicCircles = [&]() {
		for (int i = 0; i < kMaxMagicCircles; i++) {
			if (!magicCircles[i].isExist) continue;

			float age = 1.0f - (float)magicCircles[i].life / (float)kMagicCircleFrames;
			float grow = age * 4.0f;
			if (grow > 1.0f) grow = 1.0f;

			float radius = kMagicCircleRadius * grow;
			float fade = (float)magicCircles[i].life / 15.0f;
			if (fade > 1.0f) fade = 1.0f;

			unsigned int alpha = (unsigned int)(220.0f * fade);
			unsigned int color = 0x66DDFF00 | alpha;
			unsigned int fillColor = 0x66DDFF00 | (alpha / 5);

			int x = (int)magicCircles[i].x;
			int y = (int)magicCircles[i].y;
			float spin = age * 6.0f;

			Novice::DrawEllipse(x, y, (int)radius, (int)radius, 0.0f, fillColor, kFillModeSolid);
			Novice::DrawEllipse(x, y, (int)radius, (int)radius, 0.0f, color, kFillModeWireFrame);
			Novice::DrawEllipse(x, y, (int)(radius * 0.85f), (int)(radius * 0.85f), 0.0f, color, kFillModeWireFrame);

			for (int tri = 0; tri < 2; tri++) {
				float base = spin * (tri == 0 ? 1.0f : -1.0f) + tri * 3.14159265f / 3.0f;
				for (int p = 0; p < 3; p++) {
					float a = base + p * 3.14159265f * 2.0f / 3.0f;
					float b = base + (p + 1) * 3.14159265f * 2.0f / 3.0f;
					Novice::DrawLine(
						x + (int)(cosf(a) * radius * 0.85f), y + (int)(sinf(a) * radius * 0.85f),
						x + (int)(cosf(b) * radius * 0.85f), y + (int)(sinf(b) * radius * 0.85f),
						color);
				}
			}
		}
		};

	// 放射状ヒットエフェクト設定
	const int kMaxHitBursts = 20;
	HitBurst hitBursts[kMaxHitBursts] = {};

	// ボス爆発エフェクト設定
	const int kMaxBossExplosions = 100;
	BossExplosion bossExplosions[kMaxBossExplosions] = {};

	// ボス爆発パーティクル設定
	const int kMaxBossExplosionParticles = 300;
	BossExplosionParticle bossExplosionParticles[kMaxBossExplosionParticles] = {};

	// 爆弾の設定
	const int kMaxBombs = 30;
	Bomb bombs[kMaxBombs] = {};
	int bombDropTimer = 0;

	// 分身の設定
	const int kMaxBossClones = 2;
	BossClone bossClones[kMaxBossClones] = {};

	// 召喚された敵（赤）の設定
	const int kMaxSummons = 8;
	SummonEnemy summons[kMaxSummons] = {};

	// 召喚された敵の連番画像の設定（どちらも「横一列に並んだ連番画像」として切り出す）
	// ★画像に合わせて数字を直してください
	const int kBombFrameCount = 2;               // bomb.png のコマ数（128×64、64×64が2コマ）
	const int kBombFrameWidth = 64;              // bomb.png の1コマの横幅
	const int kBombFrameHeight = 64;             // bomb.png の1コマの縦幅
	const int kBombAnimeInterval = 8;            // 何フレームごとに次のコマへ進むか
	const int kExplosionFrameCount = 2;          // explosion.png のコマ数（128×64、64×64が2コマ。0コマ目が赤、1コマ目が通常）
	const int kExplosionFrameWidth = 64;         // explosion.png の1コマの横幅
	const int kExplosionFrameHeight = 64;        // explosion.png の1コマの縦幅
	const int kSummonRedHoldFrames = 15;         // 爆発の直前は、点滅をやめてずっと赤くする時間（フレーム）
	const int kSummonInflateFrames = 60;         // 自爆の何フレーム前から膨らみ始めるか
	const float kSummonDrawSize = 64.0f;         // 召喚された敵の見た目の大きさ（ピクセル）
	const float kSummonInflateMaxScale = 1.5f;   // 爆発の直前に、どれくらいの大きさまで膨らむか（倍）

	// 落ちない爆弾を置く（分身の爆弾・召喚した敵の自爆で使う）
	// ボスから伸びる太いレーザーにプレイヤーが当たっているか
	auto isPlayerInBeam = [&](float beamAngle, float beamHalfWidth) {

		float beamDirX = cosf(beamAngle);
		float beamDirY = sinf(beamAngle);

		float beamDx = playerX - bossX;
		float beamDy = playerY - bossY;

		float beamAlong = beamDx * beamDirX + beamDy * beamDirY;
		float beamSide = -beamDx * beamDirY + beamDy * beamDirX;

		return beamAlong >= 0.0f &&
			beamAlong <= kRotLaserLength &&
			fabsf(beamSide) <= beamHalfWidth + playerRadius;
		};

	// 反射レーザーの道すじを計算する（ボスから出て、画面の端で跳ね返る）
	// pathX, pathY には、折れ曲がる点が kReflectBounces + 2 個入る
	auto calcReflectPath = [&](float rayAngle, float* pathX, float* pathY) {

		float rayX = bossX;
		float rayY = bossY;
		float rayDx = cosf(rayAngle);
		float rayDy = sinf(rayAngle);

		pathX[0] = rayX;
		pathY[0] = rayY;

		for (int bounceIndex = 0; bounceIndex <= kReflectBounces; bounceIndex++) {

			// 壁にぶつかるまでの長さ（横の壁・縦の壁）
			float wallTx = 1.0e9f;
			float wallTy = 1.0e9f;

			if (rayDx > 0.0001f) {
				wallTx = (1920.0f - rayX) / rayDx;
			}
			else if (rayDx < -0.0001f) {
				wallTx = (0.0f - rayX) / rayDx;
			}

			if (rayDy > 0.0001f) {
				wallTy = (1180.0f - rayY) / rayDy;
			}
			else if (rayDy < -0.0001f) {
				wallTy = (0.0f - rayY) / rayDy;
			}

			float wallT = (wallTx < wallTy) ? wallTx : wallTy;

			rayX += rayDx * wallT;
			rayY += rayDy * wallT;

			pathX[bounceIndex + 1] = rayX;
			pathY[bounceIndex + 1] = rayY;

			// 当たった壁の向きを反転させる
			if (wallTx < wallTy) {
				rayDx = -rayDx;
			}
			else {
				rayDy = -rayDy;
			}
		}
		};

	// プレイヤーから線分 (ax,ay)-(bx,by) までの距離
	auto distPlayerToSegment = [&](float ax, float ay, float bx, float by) {

		float segDx = bx - ax;
		float segDy = by - ay;
		float segLen2 = segDx * segDx + segDy * segDy;
		float segT = 0.0f;

		if (segLen2 > 0.0f) {
			segT = ((playerX - ax) * segDx + (playerY - ay) * segDy) / segLen2;
		}

		if (segT < 0.0f) {
			segT = 0.0f;
		}

		if (segT > 1.0f) {
			segT = 1.0f;
		}

		float nearX = ax + segDx * segT;
		float nearY = ay + segDy * segT;

		return sqrtf((playerX - nearX) * (playerX - nearX) + (playerY - nearY) * (playerY - nearY));
		};

	// 点 (px,py) から線分 (ax,ay)-(bx,by) までの距離
	auto distPointToSegment = [&](float px, float py, float ax, float ay, float bx, float by) {

		float pointSegDx = bx - ax;
		float pointSegDy = by - ay;
		float pointSegLen2 = pointSegDx * pointSegDx + pointSegDy * pointSegDy;
		float pointSegT = 0.0f;

		if (pointSegLen2 > 0.0f) {
			pointSegT = ((px - ax) * pointSegDx + (py - ay) * pointSegDy) / pointSegLen2;
		}

		if (pointSegT < 0.0f) {
			pointSegT = 0.0f;
		}

		if (pointSegT > 1.0f) {
			pointSegT = 1.0f;
		}

		float pointNearX = ax + pointSegDx * pointSegT;
		float pointNearY = ay + pointSegDy * pointSegT;

		return sqrtf((px - pointNearX) * (px - pointNearX) + (py - pointNearY) * (py - pointNearY));
		};

	// 反射レーザー（reflectAngle の先頭 count 本）に、プレイヤーが入れる隙間があるか調べる
	// 隙間 = レーザーから十分離れていて、プレイヤーの今の位置から歩いて間に合う場所
	auto reflectHasGap = [&](int count) {

		// プレイヤーが入っても当たらない（ちょっと余裕をもたせた）距離
		const float kGapClearance = kReflectLaserWidth * 0.5f + playerRadius + 25.0f;

		// プレイヤーの今の位置から、この距離以内の場所なら間に合う
		const float kGapReach = 450.0f;

		// 全レーザーの道すじを先に計算しておく
		float gapPathX[kReflectMaxBeams][kReflectBounces + 2];
		float gapPathY[kReflectMaxBeams][kReflectBounces + 2];

		for (int gapBeamIndex = 0; gapBeamIndex < count; gapBeamIndex++) {
			calcReflectPath(reflectAngle[gapBeamIndex], gapPathX[gapBeamIndex], gapPathY[gapBeamIndex]);
		}

		// 画面を格子状に調べて、安全な場所が1つでもあれば隙間あり
		for (float gapX = playerRadius; gapX <= 1920.0f - playerRadius; gapX += 30.0f) {

			for (float gapY = playerRadius; gapY <= 1180.0f - playerRadius; gapY += 30.0f) {

				float gapReachDx = gapX - playerX;
				float gapReachDy = gapY - playerY;

				if (gapReachDx * gapReachDx + gapReachDy * gapReachDy > kGapReach * kGapReach) {
					continue;
				}

				int isGapSafe = 1;

				for (int gapBeamIndex = 0; gapBeamIndex < count && isGapSafe; gapBeamIndex++) {

					for (int gapSegIndex = 0; gapSegIndex <= kReflectBounces; gapSegIndex++) {

						if (distPointToSegment(
							gapX, gapY,
							gapPathX[gapBeamIndex][gapSegIndex], gapPathY[gapBeamIndex][gapSegIndex],
							gapPathX[gapBeamIndex][gapSegIndex + 1], gapPathY[gapBeamIndex][gapSegIndex + 1]) < kGapClearance) {

							isGapSafe = 0;
							break;
						}
					}
				}

				if (isGapSafe) {
					return true;
				}
			}
		}

		return false;
		};

	// 十字レーザーの向き（0回目:＋  1回目:×  2回目:＋と×を同時で、回転する）
	auto crossBeamAngle = [&](int crossWave, int crossIndex, int crossInWave) {

		if (crossWave == 0) {
			return 3.14159265f * 0.5f * (float)crossIndex;
		}

		if (crossWave == 1) {
			return 3.14159265f * 0.25f + 3.14159265f * 0.5f * (float)crossIndex;
		}

		// 3回目は、予告のあいだは止まっていて、レーザーが出てから回り始める
		float crossRotateFrames = (float)(crossInWave - kCrossWarnFrames);

		if (crossRotateFrames < 0.0f) {
			crossRotateFrames = 0.0f;
		}

		return 3.14159265f * 0.25f * (float)crossIndex + kCrossRotateSpeed * crossRotateFrames;
		};

	auto placeMineBomb = [&](float mineX, float mineY, int mineTimer, int mineHideBody) {

		for (int mineIndex = 0; mineIndex < kMaxBombs; mineIndex++) {

			if (!bombs[mineIndex].isExist) {

				bombs[mineIndex].x = mineX;
				bombs[mineIndex].y = mineY;
				bombs[mineIndex].velocityX = 0.0f;
				bombs[mineIndex].velocityY = 0.0f;
				bombs[mineIndex].isFalling = 0;
				bombs[mineIndex].isGlitch = 0;
				bombs[mineIndex].isGrowExplosion = 0;
				bombs[mineIndex].isHideBody = mineHideBody;

				bombs[mineIndex].timer = mineTimer;
				bombs[mineIndex].life = 0;
				bombs[mineIndex].exploded = 0;
				bombs[mineIndex].isExist = 1;

				break;
			}
		}
		};

	// グリッチエフェクトの設定
	const int kMaxGlitchParticles = 200;
	GlitchParticle glitchParticles[kMaxGlitchParticles] = {};

	// 画面シェイク
	int screenShakeTimer = 0;
	int vibrationTimer = 0;
	int screenShakeX = 0;
	int screenShakeY = 0;

	// 放射状ヒットエフェクトの初期化
	for (int hitBurstInitIndex = 0;
		hitBurstInitIndex < kMaxHitBursts;
		hitBurstInitIndex++) {

		hitBursts[hitBurstInitIndex].isExist = 0;
	}

	// ボス爆発エフェクトの初期化
	for (int explosionInitIndex = 0;
		explosionInitIndex < kMaxBossExplosions;
		explosionInitIndex++) {

		bossExplosions[explosionInitIndex].isExist = 0;
	}

	// ボス爆発パーティクルの初期化
	for (int particleInitIndex = 0;
		particleInitIndex < kMaxBossExplosionParticles;
		particleInitIndex++) {

		bossExplosionParticles[particleInitIndex].isExist = 0;
	}

	// 爆弾の初期化
	for (int bombInitIndex = 0; bombInitIndex < kMaxBombs; bombInitIndex++) {
		bombs[bombInitIndex].isExist = 0;
		bombs[bombInitIndex].isGlitch = 0;
		bombs[bombInitIndex].isGrowExplosion = 0;
		bombs[bombInitIndex].isHideBody = 0;
	}

	// グリッチパーティクルの初期化
	for (int glitchInitIndex = 0; glitchInitIndex < kMaxGlitchParticles; glitchInitIndex++) {
		glitchParticles[glitchInitIndex].isExist = 0;
	}

	for (int sparkInitIndex = 0; sparkInitIndex < kMaxSparks; sparkInitIndex++) {
		sparks[sparkInitIndex].isExist = 0;
	}

	for (int magicCircleInitIndex = 0; magicCircleInitIndex < kMaxMagicCircles; magicCircleInitIndex++) {
		magicCircles[magicCircleInitIndex].isExist = 0;
	}

	for (int afterInitIndex = 0; afterInitIndex < kMaxAfterImages; afterInitIndex++) {
		afterImages[afterInitIndex].isExist = 0;
	}

	int dashCooldown = 0;
	const int kDashCooldownMax = 10;

	int dashCount = 0;
	const int kMaxDashes = 4;

	const int kMaxBoxes = 16;
	BoxData boxes[kMaxBoxes] = {};
	int boxCount = 0;

	Diamond diamonds[kMaxBoxes] = {};

	BlasterBeam beams[kMaxBoxes] = {};
	LaserBeam lasers[kMaxBoxes] = {};

	const int kMaxLines = 100;
	DashLine lines[kMaxLines] = {};
	int lineCount = 0;

	// 溜め技（レーザーモードで4回のダッシュが四角になると、四角の真ん中から超極太レーザーを出す）
	int megaLaserState = 0;                      // 0:なし 1:溜め 2:発射中
	int megaLaserTimer = 0;
	float megaLaserX = 0.0f;                     // 四角の真ん中（レーザーの出る場所）
	float megaLaserY = 0.0f;
	float megaLaserAngle = 0.0f;                 // レーザーの向き（ボスのほうを向き続ける）
	const int kMegaChargeFrames = 90;            // 溜めの長さ（1.5秒）
	const int kMegaFireFrames = 300;             // レーザーを出している長さ（5秒）
	const float kMegaLaserHalfWidth = 110.0f;    // レーザーの太さの半分（超極太）
	const float kMegaLaserLength = 2600.0f;      // レーザーの長さ（画面の外まで届く）
	const int kMaxMegaGather = 160;              // 集まる粒子の最大数
	const int kMegaGatherPerAlly = 4;            // 仲間1体について飛ぶ粒子の数（仲間本体のまわりを飾る）
	MegaGatherParticle megaGather[kMaxMegaGather] = {};

	// 消費された仲間そのものが、四角の真ん中へ飛んでいく（同じ構造体を使う）
	const int kMaxMegaGatherAllies = 16;
	MegaGatherParticle megaGatherAllies[kMaxMegaGatherAllies] = {};

	// 粒子の位置（t=0:仲間のいた場所 → t=1:四角の真ん中。だんだん加速しながら、渦を巻いて集まる）
	auto megaGatherPosition = [&](const MegaGatherParticle& particle, float t, float* outX, float* outY) {

		if (t < 0.0f) {
			t = 0.0f;
		}

		float moveRate = t * t;
		float toCenterX = megaLaserX - particle.startX;
		float toCenterY = megaLaserY - particle.startY;
		float swirlRate = sinf(t * 3.1415926f) * particle.swirl * 0.25f;

		*outX = particle.startX + toCenterX * moveRate - toCenterY * swirlRate;
		*outY = particle.startY + toCenterY * moveRate + toCenterX * swirlRate;
		};

	// 仲間本体の位置（四角の真ん中のまわりを、全員が同じ半径・同じ速さ・同じ向きで、均等に並んだまま回りながら、だんだん近づいて吸い込まれる）
	const float kMegaGatherTurns = 1.25f;        // 着くまでに回る回数
	const float kMegaGatherOrbitRadius = 220.0f; // 回る円の半径（全員同じ）
	auto megaGatherAllyPosition = [&](const MegaGatherParticle& ally, float t, float* outX, float* outY) {

		if (t < 0.0f) {
			t = 0.0f;
		}

		float fromCenterX = ally.startX - megaLaserX;
		float fromCenterY = ally.startY - megaLaserY;
		float startDistance = sqrtf(fromCenterX * fromCenterX + fromCenterY * fromCenterY);
		float startAngle = atan2f(fromCenterY, fromCenterX);

		// 最初の25%で、出発の場所から円の上の持ち場へなめらかに移る（急にワープしない）
		float widenRate = t / 0.25f;

		if (widenRate > 1.0f) {
			widenRate = 1.0f;
		}

		widenRate = widenRate * widenRate * (3.0f - 2.0f * widenRate);

		// ally.swirl は「出発の角度から、円の上の持ち場までの角度のずれ」。これを足すと、全員が均等な角度間隔で並ぶ
		float angle = startAngle + ally.swirl * widenRate + 6.2831853f * kMegaGatherTurns * t;
		float radius = (startDistance + (kMegaGatherOrbitRadius - startDistance) * widenRate) * (1.0f - t * t);

		*outX = megaLaserX + cosf(angle) * radius;
		*outY = megaLaserY + sinf(angle) * radius;
		};

	const int kMegaLaserDamage = 3;              // 1フレームあたりのダメージ（300フレームで最大900）

	// プレイヤーのHP（ボスの攻撃に当たるとへる）
	const int kPlayerMaxHp = 7;
	int playerHp = kPlayerMaxHp;
	float playerHpShown = (float)kPlayerMaxHp;   // 体力ゲージの白い部分（減ったぶんがあとからゆっくり追いつく）
	int playerInvincibleTimer = 0;               // 当たったあとの無敵時間（点滅する）
	const int kPlayerInvincibleFrames = 90;      // 無敵の長さ（1.5秒）
	int isPlayerDead = 0;                        // 1 = やられた
	int playerDeadTimer = 0;
	const int kPlayerDeadFrames = 150;           // やられてから敵集めに戻るまで（2.5秒）
	const int kPlayerHealIntervalFrames = 1200;   // 体力が回復する間隔（10秒 = 60フレーム × 10）
	const int kPlayerHealAmount = 1;             // 1回で回復する体力
	int playerHealTimer = 0;                     // 次の回復までの数え（体力が満タンの間は 0 のまま）
	int playerHealFlashTimer = 0;                // 回復したときに体力ゲージを光らせる時間

	// 爆弾の爆発の大きさ（当たる範囲と、爆発の円の大きさ）
	const float kBombExplosionRadius = 120.0f;         // 通常の爆弾
	const float kGlitchBombExplosionRadius = 120.0f;   // グリッチ爆弾

	// 弾の追尾
	const float kBeamHomingRate = 1.0f;          // 1.0 = 毎フレームボスのほうへ向きを合わせる（絶対に当たる）。小さくすると曲がり方がゆるくなる

	// ダッシュのスタミナ
	const float kStaminaMax = 100.0f;
	const float kDashStaminaCost = 20.0f;        // ダッシュ1回で減る量（満タンで5回）
	const float kStaminaRegen = 0.6f;            // 1フレームで回復する量
	const int kStaminaRegenDelay = 40;           // ダッシュしてから回復が始まるまでのフレーム数
	float stamina = kStaminaMax;
	int staminaRegenTimer = 0;
	int staminaFlashTimer = 0;                   // スタミナが足りないとき、ゲージを赤く点滅させる

	// 砲台の初期化
	for (int boxInitIndex = 0; boxInitIndex < kMaxBoxes; boxInitIndex++) {
		boxes[boxInitIndex].isExist = 0;
		diamonds[boxInitIndex].isExist = 0;
		diamonds[boxInitIndex].openSize = 0.0f;
		boxes[boxInitIndex].delay = 0;
		beams[boxInitIndex].isShot = 0;

		lasers[boxInitIndex].isShot = 0;
		lasers[boxInitIndex].length = 0.0f;
		lasers[boxInitIndex].timer = 100;
		lasers[boxInitIndex].sparkMade = 0;
		lasers[boxInitIndex].shakeMade = 0;
	}

	for (int lineInitIndex = 0; lineInitIndex < kMaxLines; lineInitIndex++) {
		lines[lineInitIndex].isExist = 0;
	}

	int isAttacking = 0;
	int attackTimer = 0;
	int currentAttackIndex = 0;
	int currentFrame = 0;
	int isCurrentFrameCount = 0;

	int attackType = 1;
	int hasSwitchedAttack = 0;   // 1 = 攻撃を一度でも切り替えた（切り替えたら、案内の文字は出さない）
	int attackSwitchFlashTimer = 0;   // 攻撃を切り替えた直後、プレイヤーの輪を光らせる残りフレーム

	// ステージ（ボス戦前）の設定
	const int kSceneStage = 0;
	const int kSceneBoss = 1;
	const int kSceneTitle = 2;
	const int kSceneTutorial = 3;
	const int kSceneClear = 4;   // ゲームクリア

	// 背景のスクロール設定（下に流れてループする）
	float backgroundScrollY = 0.0f;
	const float kBackgroundScrollSpeed = 2.0f;

	// 第3形態の背景（入るとき：猛スピードで流れて真っ黒 → 薄暗い赤 → 目が開いて、ずっとプレイヤーを見ている）
	int bg3Timer = 0;                              // 第3形態に入ってからのフレーム数（第3形態じゃないときは0）
	float bg3EyeTargetX = 0.0f;                    // 目が見る先（プレイヤーの場所を、なめらかに追いかける）
	float bg3EyeTargetY = 0.0f;
	const int kBg3FastFrames = 90;                 // 背景がどんどん速く流れる長さ
	const float kBg3MaxScrollSpeed = 110.0f;      // いちばん速いときに、1フレームで流れる量
	const int kBg3BlackFrames = 80;                // ここまでに真っ黒になる
	const int kBg3LightenStart = 120;             // 真っ黒から、少し明るくなり始める（星がうっすら見える）
	const int kBg3LightenFrames = 60;              // 少し明るくなるまでの長さ
	const int kBg3EyeStart = 200;                  // 目が開き始める
	const int kBg3EyeOpenFrames = 50;              // 目が開ききるまでの長さ
	const float kBg3BigEyeX = 960.0f;              // 真ん中の大きな目の場所
	const float kBg3BigEyeY = 560.0f;

	// 背景の目のまばたき（ランダムなタイミングで閉じて、閉じている間に目の色がランダムに変わる）
	// まばたきの長さは毎回ランダム（60フレーム＝約1秒）
	const int kBg3BlinkHalfMin = 60;               // 閉じる（開く）長さの最短
	const int kBg3BlinkHalfMax = 120;              // 閉じる（開く）長さの最長
	const int kBg3BlinkHoldMin = 30;               // 閉じたままの長さの最短
	const int kBg3BlinkHoldMax = 120;              // 閉じたままの長さの最長
	const int kBg3BlinkIntervalMin = 300;          // 次のまばたきまで開いている長さの最短
	const int kBg3BlinkIntervalMax = 600;          // 次のまばたきまで開いている長さの最長
	int bg3BlinkFrames = kBg3BlinkHalfMin * 2;     // 今回の「閉じる＋開く」の長さ
	int bg3BlinkHoldFrames = kBg3BlinkHoldMin;     // 今回の閉じたままの長さ
	int bg3IrisIndex = 0;                          // 今の目の種類（eyeTextures の番号）
	int bg3BlinkTimer = -1;                        // -1 = まばたきしていない。0以上 = まばたき中の経過フレーム
	int bg3NextBlink = 0;                          // 次のまばたきまでの残りフレーム数

	// 目の色の出やすさ（残りは赤目と青目で半分ずつ）
	const int kBg3BlackEyeRate = 60;               // 黒目が出る確率（%）

	// 赤目が開いている間の強化
	const float kRedEyeMoveRate = 2.0f;            // ボスの移動速度の倍率
	const int kRedEyeTimerStep = 3;                // 攻撃までのタイマーが1フレームで進む量（3 = 間隔が約3分の1）
	const int kRedEyeAttackStep = 2;               // 攻撃中のタイマーが1フレームで進む量（2 = 2倍速）

	// 青目が開いている間のプレイヤーの強化
	const float kBlueEyeStaminaRate = 2.0f;        // スタミナの回復の倍率
	const float kBlueEyeShotRate = 1.8f;           // 弾とレーザーの速さの倍率

	// 背景を描画する（画像2枚を縦に並べて、下に動かしながらループさせる）
	auto drawBackground = [&]() {
		int bgY = (int)backgroundScrollY;
		Novice::DrawSprite(0, bgY, backgroundTexture, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF);
		Novice::DrawSprite(0, bgY - 1180, backgroundTexture, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF);
		};

	// ボス戦の背景を描く（第3形態は、星空 → 真っ黒 → 薄暗い赤 → 目、と変わる）
	auto drawBossBackground = [&]() {

		drawBackground();

		if (bg3Timer <= 0) {
			return;
		}

		auto bgColor = [](int r, int g, int b, int a) -> unsigned int {
			return ((unsigned int)r << 24) | ((unsigned int)g << 16) | ((unsigned int)b << 8) | (unsigned int)a;
			};

		// 暗くする幕（最初は真っ黒になって、そのあと少しだけ明るくなる。赤くはしない）
		int veilA = 255;

		if (bg3Timer < kBg3BlackFrames) {
			veilA = 255 * bg3Timer / kBg3BlackFrames;
		}
		else if (bg3Timer >= kBg3LightenStart) {

			float lightenRate = (float)(bg3Timer - kBg3LightenStart) / (float)kBg3LightenFrames;

			if (lightenRate > 1.0f) {
				lightenRate = 1.0f;
			}

			veilA = 255 - (int)(40.0f * lightenRate);
		}

		Novice::DrawBox(0, 0, 1920, 1180, 0.0f, bgColor(0, 0, 0, veilA), kFillModeSolid);

		// 目（真ん中に大きな目。ゆっくり開いて、ときどきまばたきする。黒目はいつもプレイヤーを見ている）
		if (bg3Timer >= kBg3EyeStart) {

			// 真ん中の大きな目（だんだん開く。ときどきまばたきする。黒目はプレイヤーのほうを向く）
			{
				float bigEyeOpen = (float)(bg3Timer - kBg3EyeStart) / (float)kBg3EyeOpenFrames;

				if (bigEyeOpen > 1.0f) {
					bigEyeOpen = 1.0f;
				}

				// ゆっくり開き始めて、ゆっくり開ききる
				bigEyeOpen = bigEyeOpen * bigEyeOpen * (3.0f - 2.0f * bigEyeOpen);

				// まばたき（1秒かけて閉じ、1秒閉じたままにして、1秒かけて開く）
				if (bg3BlinkTimer >= 0) {
					int blinkHalfFrames = bg3BlinkFrames / 2;
					float blinkOpenRate = 0.0f;

					if (bg3BlinkTimer < blinkHalfFrames) {
						blinkOpenRate = 1.0f - (float)bg3BlinkTimer / (float)blinkHalfFrames;
					}
					else if (bg3BlinkTimer >= blinkHalfFrames + bg3BlinkHoldFrames) {
						blinkOpenRate = (float)(bg3BlinkTimer - blinkHalfFrames - bg3BlinkHoldFrames) / (float)blinkHalfFrames;
					}

					if (blinkOpenRate > 1.0f) {
						blinkOpenRate = 1.0f;
					}
					bigEyeOpen *= blinkOpenRate;
				}

				const float kBigEyeStrength = 0.35f;   // 目の濃さ（1.0 = くっきり。小さいほど薄く、背景に溶け込む）

				// 黒い背景に目の色をまぜて、薄くする
				auto bigEyeMix = [&](int r, int g, int b) -> unsigned int {
					int mixR = (int)((float)r * kBigEyeStrength);
					int mixG = (int)((float)g * kBigEyeStrength);
					int mixB = (int)((float)b * kBigEyeStrength);
					return bgColor(mixR, mixG, mixB, 255);
					};

				const float kBigEyeHalfWidth = 430.0f;
				const float kBigEyeHalfHeight = 230.0f;
				const int kBigEyeColumnWidth = 5;
				const int kBigIrisImageSize = 250;           // redeyes.png の大きさ（正方形）
				const float kBigIrisImageScale = 1.0f;       // 中の目の倍率（1.0 や 2.0 のように整数だと、ドットがきれいに出る）
				const float kBigIrisImageCenter = 128.0f;    // 画像の中で、丸の中心がある位置（横も縦も同じ）

				// 黒目は、プレイヤーのいるほうへずれる
				float bigLookX = (bg3EyeTargetX - kBg3BigEyeX) * 0.30f;
				float bigLookY = (bg3EyeTargetY - kBg3BigEyeY) * 0.22f;

				if (bigLookX < -170.0f) bigLookX = -170.0f;
				if (bigLookX > 170.0f) bigLookX = 170.0f;
				if (bigLookY < -70.0f) bigLookY = -70.0f;
				if (bigLookY > 70.0f) bigLookY = 70.0f;

				float bigIrisX = kBg3BigEyeX + bigLookX;
				float bigIrisY = kBg3BigEyeY + bigLookY;


				// 中の目（eyeTextures の画像）を、まぶたの形でカットしながら、縦の細い帯で描く
				int irisCenterX = (int)bigIrisX;
				int irisCenterY = (int)bigIrisY;
				float irisDrawSize = (float)kBigIrisImageSize * kBigIrisImageScale;
				float irisLeft = (float)irisCenterX - kBigIrisImageCenter * kBigIrisImageScale;
				float irisTop = (float)irisCenterY - kBigIrisImageCenter * kBigIrisImageScale;

				// 白目と同じように暗くする（背景になじませる）
				unsigned int irisTint = bigEyeMix(255, 255, 255);

				auto drawBigIrisStrip = [&](int columnX, float lidTop, float lidBottom) {

					// この帯が、画像の左から何ピクセル目〜何ピクセル目にあたるか
					int stripSrcLeft = (int)floorf(((float)columnX - irisLeft) / kBigIrisImageScale);
					int stripSrcRight = (int)ceilf(((float)(columnX + kBigEyeColumnWidth) - irisLeft) / kBigIrisImageScale);

					if (stripSrcLeft < 0) {
						stripSrcLeft = 0;
					}

					if (stripSrcRight > kBigIrisImageSize) {
						stripSrcRight = kBigIrisImageSize;
					}

					if (stripSrcRight <= stripSrcLeft) {
						return;
					}

					// まぶたの外にはみ出す部分は描かない
					float stripTop = irisTop;
					float stripBottom = irisTop + irisDrawSize;

					if (stripTop < lidTop) {
						stripTop = lidTop;
					}

					if (stripBottom > lidBottom) {
						stripBottom = lidBottom;
					}

					if (stripBottom <= stripTop) {
						return;
					}

					int stripSrcTop = (int)floorf((stripTop - irisTop) / kBigIrisImageScale);
					int stripSrcBottom = (int)ceilf((stripBottom - irisTop) / kBigIrisImageScale);

					if (stripSrcTop < 0) {
						stripSrcTop = 0;
					}

					if (stripSrcBottom > kBigIrisImageSize) {
						stripSrcBottom = kBigIrisImageSize;
					}

					if (stripSrcBottom <= stripSrcTop) {
						return;
					}

					int stripSrcWidth = stripSrcRight - stripSrcLeft;
					int stripSrcHeight = stripSrcBottom - stripSrcTop;

					Novice::DrawSpriteRect(
						(int)(irisLeft + (float)stripSrcLeft * kBigIrisImageScale),
						(int)(irisTop + (float)stripSrcTop * kBigIrisImageScale),
						stripSrcLeft,
						stripSrcTop,
						stripSrcWidth,
						stripSrcHeight,
						eyeTextures[bg3IrisIndex],
						((float)stripSrcWidth / (float)kBigIrisImageSize) * kBigIrisImageScale,
						((float)stripSrcHeight / (float)kBigIrisImageSize) * kBigIrisImageScale,
						0.0f,
						irisTint
					);
					};

				for (int bigColumn = -(int)kBigEyeHalfWidth; bigColumn < (int)kBigEyeHalfWidth; bigColumn += kBigEyeColumnWidth) {

					float bigColumnOffset = (float)bigColumn + (float)kBigEyeColumnWidth * 0.5f;
					float bigU = bigColumnOffset / kBigEyeHalfWidth;
					float bigShape = powf(1.0f - bigU * bigU, 0.75f);

					// まぶた（上は少し高く、下は少し低い）
					float bigLidTop = kBg3BigEyeY - kBigEyeHalfHeight * 1.05f * bigShape * bigEyeOpen;
					float bigLidBottom = kBg3BigEyeY + kBigEyeHalfHeight * 0.85f * bigShape * bigEyeOpen;

					if (bigLidBottom - bigLidTop < 1.0f) {
						continue;
					}

					int bigColumnX = (int)(kBg3BigEyeX + (float)bigColumn);

					// 白目（端ほど暗く赤くなる）
					float bigEdge = bigU * bigU;
					int bigScleraR = 175 - (int)(70.0f * bigEdge);
					int bigScleraG = 150 - (int)(95.0f * bigEdge);
					int bigScleraB = 135 - (int)(95.0f * bigEdge);

					Novice::DrawBox(bigColumnX, (int)bigLidTop, kBigEyeColumnWidth, (int)(bigLidBottom - bigLidTop) + 1, 0.0f, bigEyeMix(bigScleraR, bigScleraG, bigScleraB), kFillModeSolid);

					// 中の目（eyeTextures の画像）
					drawBigIrisStrip(bigColumnX, bigLidTop, bigLidBottom);

					// まぶたのふち
					Novice::DrawBox(bigColumnX, (int)bigLidTop - 3, kBigEyeColumnWidth, 6, 0.0f, bigEyeMix(20, 0, 0), kFillModeSolid);
					Novice::DrawBox(bigColumnX, (int)bigLidBottom - 3, kBigEyeColumnWidth, 6, 0.0f, bigEyeMix(20, 0, 0), kFillModeSolid);
				}
			}
		}
		};
	int scene = kSceneTitle;

	// タイトル画面の設定
	int titleTimer = 0;                          // タイトルのアニメーション用
	int clearTimer = 0;                          // ゲームクリア画面のアニメーション用
	int titleStartTimer = 0;                     // スタートを押してからボス戦に入るまでの点滅時間（0 = まだ押していない）
	const int kTitleStartFrames = 30;
	int titleSelect = 0;                         // 選んでいるボタン（0 = PLAY、1 = TUTORIAL）
	int titleChosen = 0;                         // 押したボタン（点滅が終わったあとの行き先）

	// ステージのプレイヤー
	float stagePlayerX = 960.0f;
	float stagePlayerY = 1000.0f;
	const float kStageSpeed = 8.0f;

	// 扉の設定
	const float kDoorX = 960.0f;
	const float kDoorY = 170.0f;
	const float kDoorWidth = 160.0f;
	const float kDoorHeight = 220.0f;

	// 敵（野生＝赤、仲間＝青）の設定
	const int kMaxStageEnemies = 50;
	const float kStageEnemyRadius = 12.0f;
	StageEnemy stageEnemies[kMaxStageEnemies] = {};
	int allyCount = 0;

	// 呼びかけ（仲間を集める波）の設定
	const int kCallFrames = 20;
	const float kCallStartRadius = 30.0f;
	const float kCallSpeed = 14.0f;
	const int kCallCooldownMax = 30;
	int callTimer = 0;
	int callCooldown = 0;
	float callRadius = 0.0f;

	// エイム線の設定（SPACE長押しで表示、離したら呼びかけ）
	const float kAimLength = kCallStartRadius + kCallSpeed * (kCallFrames - 1);   // エイム線の長さ（呼びかけの円の端まで）
	float aimDirX = 0.0f;              // エイムの向き（最後に動いた向き。最初は上＝扉の方向）
	float aimDirY = -1.0f;
	float aimEndX = 0.0f;              // エイム線の先端
	float aimEndY = 0.0f;
	float callCenterX = 0.0f;          // 呼びかけの波の中心
	float callCenterY = 0.0f;
	int isAiming = 0;                  // 1 = SPACE長押し中
	int preAiming = 0;

	// 仲間がプレイヤーの後ろに群れでついてくる設定（ピクミン風）
	const float kFlockSpacing = 18.0f;      // 群れの密度（小さいほどぎゅっと集まる）
	const float kFlockGap = 45.0f;          // プレイヤーと群れの間の距離
	float behindDirX = 0.0f;                // 「後ろ」の向き（プレイヤーの進行方向の逆）
	float behindDirY = 1.0f;
	float prevFollowX = 0.0f;
	float prevFollowY = 0.0f;
	int followTimer = 0;

	// 後ろの向きをリセットする
	auto resetFollow = [&](float x, float y) {
		behindDirX = 0.0f;
		behindDirY = 1.0f;
		prevFollowX = x;
		prevFollowY = y;
		};

	// プレイヤーの動きから「後ろ」の向きをゆっくり更新する
	auto updateBehindDir = [&](float x, float y) {
		float moveDx = x - prevFollowX;
		float moveDy = y - prevFollowY;
		float moveLen = sqrtf(moveDx * moveDx + moveDy * moveDy);

		prevFollowX = x;
		prevFollowY = y;
		followTimer++;

		if (moveLen > 0.5f) {
			behindDirX += (-moveDx / moveLen - behindDirX) * 0.08f;
			behindDirY += (-moveDy / moveLen - behindDirY) * 0.08f;

			float dirLen = sqrtf(behindDirX * behindDirX + behindDirY * behindDirY);

			if (dirLen > 0.001f) {
				behindDirX /= dirLen;
				behindDirY /= dirLen;
			}
			else {
				behindDirX = 0.0f;
				behindDirY = 1.0f;
			}
		}
		};

	// 仲間 index 番目の「群れの中の定位置」（プレイヤーの後ろのかたまり）
	auto getAllySlot = [&](int index, int total, float playerPosX, float playerPosY, float& slotOutX, float& slotOutY) {
		float maxRadius = kFlockSpacing * sqrtf((float)(total > 1 ? total : 1));

		// 群れの中心はプレイヤーの後ろ
		float centerX = playerPosX + behindDirX * (kFlockGap + maxRadius);
		float centerY = playerPosY + behindDirY * (kFlockGap + maxRadius);

		// 画面の中に収める範囲
		float limitLeft = kStageEnemyRadius + 8.0f;
		float limitRight = 1920.0f - limitLeft;
		float limitTop = limitLeft;
		float limitBottom = 1180.0f - limitLeft;

		// 群れ全体が画面に収まるように、中心を内側へ寄せる
		if (centerX < limitLeft + maxRadius) centerX = limitLeft + maxRadius;
		if (centerX > limitRight - maxRadius) centerX = limitRight - maxRadius;
		if (centerY < limitTop + maxRadius) centerY = limitTop + maxRadius;
		if (centerY > limitBottom - maxRadius) centerY = limitBottom - maxRadius;

		// ひまわり状に敷き詰める（人数が増えても密度が一定）
		float angle = (float)index * 2.39996f;
		float radius = kFlockSpacing * sqrtf((float)index + 0.5f);

		// ちょっとふらふらさせてゆるい感じにする
		float wobbleX = sinf((float)followTimer * 0.07f + (float)index * 1.7f) * 4.0f;
		float wobbleY = cosf((float)followTimer * 0.06f + (float)index * 2.3f) * 4.0f;

		slotOutX = centerX + cosf(angle) * radius + wobbleX;
		slotOutY = centerY + sinf(angle) * radius + wobbleY;

		// 念のため、1体ずつも画面の中に収める
		if (slotOutX < limitLeft) slotOutX = limitLeft;
		if (slotOutX > limitRight) slotOutX = limitRight;
		if (slotOutY < limitTop) slotOutY = limitTop;
		if (slotOutY > limitBottom) slotOutY = limitBottom;
		};

	// 仲間ごとに追いかける速さを少しずつ変える（遅れてついてくる子がいる）
	auto getAllyFollowRate = [&](int index) {
		return 0.07f + (float)(index % 5) * 0.012f;
		};

	// 仲間の弾の設定
	const int kMaxAllyBullets = 64;
	AllyBullet allyBullets[kMaxAllyBullets] = {};
	const float kAllyBulletSpeed = 18.0f;

	for (int allyBulletInitIndex = 0; allyBulletInitIndex < kMaxAllyBullets; allyBulletInitIndex++) {
		allyBullets[allyBulletInitIndex].isExist = 0;
	}

	// 四角の仲間召喚の設定（弾モードでダッシュ4回の軌道線が四角になったら、仲間を呼ぶ。呼んだ仲間は極太レーザーを撃つときに消費される）
	const int kSquareAllyCount = 2;              // 四角1回で呼ぶ仲間の数（5回で10体）
	const int kMegaLaserAllyCost = 10;           // 極太レーザーを撃つのに必要な（消費する）仲間の数

	// 集めちゃダメな敵（紫）の設定
	const int kMaxBadEnemies = 8;
	const int kBadBombFrames = 120;             // 集めてから爆発するまで（2秒）
	const float kBadBlastRadius = 90.0f;        // 巻き込む範囲
	const float kBadBlastScale = 1.3f;          // 爆発画像の大きさ（本体）
	const float kBadVictimScale = 0.6f;         // 爆発画像の大きさ（巻き込まれた仲間）
	const int kMaxSmallExplosions = 64;
	const int kSmallExplosionFrames = 25;       // 爆発アニメの長さ（フレーム）
	BadEnemy badEnemies[kMaxBadEnemies] = {};
	SmallExplosion smallExplosions[kMaxSmallExplosions] = {};

	// 爆発エフェクトを1つ出す
	auto spawnSmallExplosion = [&](float x, float y, float scale) {

		for (int spawnIndex = 0; spawnIndex < kMaxSmallExplosions; spawnIndex++) {

			if (!smallExplosions[spawnIndex].isExist) {
				smallExplosions[spawnIndex].x = x;
				smallExplosions[spawnIndex].y = y;
				smallExplosions[spawnIndex].scale = scale;
				smallExplosions[spawnIndex].life = kSmallExplosionFrames;
				smallExplosions[spawnIndex].isExist = 1;
				return;
			}
		}
		};

	for (int badEnemyInitIndex = 0; badEnemyInitIndex < kMaxBadEnemies; badEnemyInitIndex++) {

		badEnemies[badEnemyInitIndex].x = 100.0f + (float)(rand() % 1720);
		badEnemies[badEnemyInitIndex].y = 400.0f + (float)(rand() % 500);
		badEnemies[badEnemyInitIndex].velocityX = 0.0f;
		badEnemies[badEnemyInitIndex].velocityY = 0.0f;
		badEnemies[badEnemyInitIndex].wanderTimer = rand() % 60;
		badEnemies[badEnemyInitIndex].isCollected = 0;
		badEnemies[badEnemyInitIndex].bombTimer = 0;
		badEnemies[badEnemyInitIndex].isExist = 1;
	}

	for (int smallExplosionInitIndex = 0; smallExplosionInitIndex < kMaxSmallExplosions; smallExplosionInitIndex++) {
		smallExplosions[smallExplosionInitIndex].isExist = 0;
	}

	// ステージの敵の初期化
	for (int stageEnemyInitIndex = 0; stageEnemyInitIndex < kMaxStageEnemies; stageEnemyInitIndex++) {

		stageEnemies[stageEnemyInitIndex].x = 100.0f + (float)(rand() % 1720);
		stageEnemies[stageEnemyInitIndex].y = 400.0f + (float)(rand() % 500);
		stageEnemies[stageEnemyInitIndex].velocityX = 0.0f;
		stageEnemies[stageEnemyInitIndex].velocityY = 0.0f;
		stageEnemies[stageEnemyInitIndex].wanderTimer = rand() % 60;
		stageEnemies[stageEnemyInitIndex].flash = 0;
		stageEnemies[stageEnemyInitIndex].shootTimer = 0;
		stageEnemies[stageEnemyInitIndex].isAlly = 0;
		stageEnemies[stageEnemyInitIndex].isExist = 1;
	}

	// 後ろの向きの初期化
	resetFollow(stagePlayerX, stagePlayerY);

	// ==============================
	// SHIFTスキップ用：状態のリセット処理
	// ==============================

	// プレイヤーにダメージを与える。当たったときだけ true を返す
	// （無敵中・ダッシュで移動中・やられたあとは当たらない）
	auto damagePlayer = [&](int damage) {

		if (isPlayerDead || playerInvincibleTimer > 0 || dashMoveTimer > 0) {
			return false;
		}

		playerHp -= damage;
		playerInvincibleTimer = kPlayerInvincibleFrames;

		screenShakeTimer = 10 + damage * 5;
		Controller::SetVibration(60000, 60000);
		vibrationTimer = 3;

		if (playerHp <= 0) {
			playerHp = 0;
			isPlayerDead = 1;
			playerDeadTimer = 0;
		}

		return true;
		};

	// 4回のダッシュの軌道線が「四角」になっているか調べる（なっていれば真ん中の位置を返す）
	// 四角の条件：
	//   ・4本とも、ある程度の長さがある（壁にぶつかって短くなっていない）
	//   ・線がつながっていて、4本目の終わりが1本目の始まりに戻ってくる
	//   ・毎回およそ90度ずつ、同じ向きに曲がっている
	auto detectSquareDash = [&](float& centerOutX, float& centerOutY) {

		if (lineCount < 4) {
			return false;
		}

		const int firstLine = lineCount - 4;
		const float kSquareJoinTolerance = 150.0f;   // つなぎ目・閉じ目のずれの許容
		const float kSquareMinSide = 60.0f;          // これより短い辺は四角と認めない
		const float kPi = 3.14159265f;

		float sideAngle[4];

		for (int squareIndex = 0; squareIndex < 4; squareIndex++) {

			float sideDx = lines[firstLine + squareIndex].endX - lines[firstLine + squareIndex].startX;
			float sideDy = lines[firstLine + squareIndex].endY - lines[firstLine + squareIndex].startY;

			if (sideDx * sideDx + sideDy * sideDy < kSquareMinSide * kSquareMinSide) {
				return false;
			}

			sideAngle[squareIndex] = atan2f(sideDy, sideDx);
		}

		float turnSign = 0.0f;

		for (int squareIndex = 0; squareIndex < 4; squareIndex++) {

			int nextIndex = (squareIndex + 1) % 4;

			// つながっているか（4本目→1本目は閉じているか）
			float joinDx = lines[firstLine + nextIndex].startX - lines[firstLine + squareIndex].endX;
			float joinDy = lines[firstLine + nextIndex].startY - lines[firstLine + squareIndex].endY;

			if (joinDx * joinDx + joinDy * joinDy > kSquareJoinTolerance * kSquareJoinTolerance) {
				return false;
			}

			// 曲がる角度（60度〜120度）と、曲がる向き
			float turn = sideAngle[nextIndex] - sideAngle[squareIndex];

			while (turn > kPi) {
				turn -= kPi * 2.0f;
			}

			while (turn < -kPi) {
				turn += kPi * 2.0f;
			}

			if (fabsf(turn) < kPi / 3.0f || fabsf(turn) > kPi * 2.0f / 3.0f) {
				return false;
			}

			float thisSign = (turn > 0.0f) ? 1.0f : -1.0f;

			if (squareIndex == 0) {
				turnSign = thisSign;
			}
			else if (thisSign != turnSign) {
				return false;
			}
		}

		// 真ん中（8つの端点の平均）
		float sumX = 0.0f;
		float sumY = 0.0f;

		for (int squareIndex = 0; squareIndex < 4; squareIndex++) {
			sumX += lines[firstLine + squareIndex].startX + lines[firstLine + squareIndex].endX;
			sumY += lines[firstLine + squareIndex].startY + lines[firstLine + squareIndex].endY;
		}

		centerOutX = sumX / 8.0f;
		centerOutY = sumY / 8.0f;

		return true;
		};

	// 四角で呼んだ仲間の数を数える
	auto countSummonedAllies = [&]() {

		int triAllyTotal = 0;

		for (int triCountIndex = 0; triCountIndex < kMaxStageEnemies; triCountIndex++) {

			if (stageEnemies[triCountIndex].isExist && stageEnemies[triCountIndex].isAlly && stageEnemies[triCountIndex].isSummonedAlly) {
				triAllyTotal++;
			}
		}

		return triAllyTotal;
		};

	// 四角で呼んだ仲間を指定した数だけ消費する（極太レーザーを撃つとき）
	auto consumeSummonedAllies = [&](int consumeCount) {

		int consumed = 0;

		for (int triUseIndex = 0; triUseIndex < kMaxStageEnemies && consumed < consumeCount; triUseIndex++) {

			if (!stageEnemies[triUseIndex].isExist || !stageEnemies[triUseIndex].isAlly || !stageEnemies[triUseIndex].isSummonedAlly) {
				continue;
			}

			// 消えるときの火花
			for (int triUseSparkCount = 0; triUseSparkCount < 6; triUseSparkCount++) {

				for (int triUseSparkIndex = 0; triUseSparkIndex < kMaxSparks; triUseSparkIndex++) {

					if (!sparks[triUseSparkIndex].isExist) {

						sparks[triUseSparkIndex].x = stageEnemies[triUseIndex].x;
						sparks[triUseSparkIndex].y = stageEnemies[triUseIndex].y;
						sparks[triUseSparkIndex].velocityX = static_cast<float>(rand() % 100 - 50) / 10.0f;
						sparks[triUseSparkIndex].velocityY = static_cast<float>(rand() % 100 - 50) / 10.0f;
						sparks[triUseSparkIndex].life = 25;
						sparks[triUseSparkIndex].isExist = 1;

						break;
					}
				}
			}

			// 仲間本体が、四角の真ん中へ集まっていく
			for (int gatherAllyIndex = 0; gatherAllyIndex < kMaxMegaGatherAllies; gatherAllyIndex++) {

				if (!megaGatherAllies[gatherAllyIndex].isExist) {

					megaGatherAllies[gatherAllyIndex].startX = stageEnemies[triUseIndex].x;
					megaGatherAllies[gatherAllyIndex].startY = stageEnemies[triUseIndex].y;
					megaGatherAllies[gatherAllyIndex].swirl = 0.0f;   // 回るときの持ち場の角度（下で、全員ぶんをそろえて決める）
					megaGatherAllies[gatherAllyIndex].timer = 0;
					megaGatherAllies[gatherAllyIndex].duration = 75;   // 全員同じ長さ（溜めの90フレームの中で着く）
					megaGatherAllies[gatherAllyIndex].isExist = 1;

					break;
				}
			}

			// 仲間のまわりから、光の粒も一緒に集まっていく
			for (int gatherSpawnCount = 0; gatherSpawnCount < kMegaGatherPerAlly; gatherSpawnCount++) {

				for (int gatherSpawnIndex = 0; gatherSpawnIndex < kMaxMegaGather; gatherSpawnIndex++) {

					if (!megaGather[gatherSpawnIndex].isExist) {

						megaGather[gatherSpawnIndex].startX = stageEnemies[triUseIndex].x + (float)(rand() % 41 - 20);
						megaGather[gatherSpawnIndex].startY = stageEnemies[triUseIndex].y + (float)(rand() % 41 - 20);
						megaGather[gatherSpawnIndex].swirl = (float)(rand() % 201 - 100) / 100.0f;
						megaGather[gatherSpawnIndex].timer = -(rand() % 13);
						megaGather[gatherSpawnIndex].duration = 45 + rand() % 30;   // 溜め（90フレーム）の中で集まりきる
						megaGather[gatherSpawnIndex].isExist = 1;

						break;
					}
				}
			}

			stageEnemies[triUseIndex].isSummonedAlly = 0;
			stageEnemies[triUseIndex].isAlly = 0;
			stageEnemies[triUseIndex].isExist = 0;

			consumed++;
		}

		// 回るときの持ち場を、円の上に均等（360度÷人数）に割り当てる。今いる角度の順にしておくと、交差しにくい
		int gatherTotal = 0;

		for (int gatherCountIndex = 0; gatherCountIndex < kMaxMegaGatherAllies; gatherCountIndex++) {
			if (megaGatherAllies[gatherCountIndex].isExist) {
				gatherTotal++;
			}
		}

		// 持ち場の基準は、いちばん小さい角度にいる仲間の出発角
		float gatherBaseAngle = 3.1415926f;

		for (int gatherBaseIndex = 0; gatherBaseIndex < kMaxMegaGatherAllies; gatherBaseIndex++) {

			if (!megaGatherAllies[gatherBaseIndex].isExist) {
				continue;
			}

			float baseCandidate = atan2f(megaGatherAllies[gatherBaseIndex].startY - megaLaserY, megaGatherAllies[gatherBaseIndex].startX - megaLaserX);

			if (baseCandidate < gatherBaseAngle) {
				gatherBaseAngle = baseCandidate;
			}
		}

		for (int gatherSlotIndex = 0; gatherSlotIndex < kMaxMegaGatherAllies; gatherSlotIndex++) {

			if (!megaGatherAllies[gatherSlotIndex].isExist) {
				continue;
			}

			float slotAngle = atan2f(megaGatherAllies[gatherSlotIndex].startY - megaLaserY, megaGatherAllies[gatherSlotIndex].startX - megaLaserX);
			int slotRank = 0;

			for (int gatherOtherIndex = 0; gatherOtherIndex < kMaxMegaGatherAllies; gatherOtherIndex++) {

				if (gatherOtherIndex == gatherSlotIndex || !megaGatherAllies[gatherOtherIndex].isExist) {
					continue;
				}

				float otherAngle = atan2f(megaGatherAllies[gatherOtherIndex].startY - megaLaserY, megaGatherAllies[gatherOtherIndex].startX - megaLaserX);

				if (otherAngle < slotAngle || (otherAngle == slotAngle && gatherOtherIndex < gatherSlotIndex)) {
					slotRank++;
				}
			}

			// 持ち場の角度（基準から 360度÷人数 ずつ均等）までの、今の角度からのずれ（-180〜180度にそろえる）
			float gatherTargetAngle = gatherBaseAngle + 6.2831853f * (float)slotRank / (float)gatherTotal;
			float gatherAngleGap = gatherTargetAngle - slotAngle;

			while (gatherAngleGap > 3.1415926f) {
				gatherAngleGap -= 6.2831853f;
			}

			while (gatherAngleGap < -3.1415926f) {
				gatherAngleGap += 6.2831853f;
			}

			megaGatherAllies[gatherSlotIndex].swirl = gatherAngleGap;
		}
		};

	// ボス戦の状態を、指定した形態の開始時点に戻す（1:第1形態 2:第2形態 3:第3形態）
	auto resetBossFight = [&](int phase) {

		// ボス本体
		bossPhase = phase;
		bg3Timer = 0;
		setumeiPage = 0;
		setumeiClosing = 0;
		bossIntroStage = 0;
		bossIntroTimer = 0;
		bossWarpTimer = 0;
		bossShieldMax = (phase == 1) ? kBossShieldMax : (phase == 2) ? kBossShieldMax2 : kBossShieldMax3;
		bossShield = bossShieldMax;
		bossBarrier = (phase == 3) ? kBossBarrierMax : 0;
		bossBarrierBreakTimer = 0;
		barrierHitTimer = 0;

		// もやと、操作反転も消す
		for (int fogResetIndex = 0; fogResetIndex < kMaxFogs; fogResetIndex++) {
			fogClouds[fogResetIndex].isExist = 0;
		}
		playerReverseTimer = 0;

		for (int shardResetIndex = 0; shardResetIndex < kMaxBarrierShards; shardResetIndex++) {
			barrierShards[shardResetIndex].isExist = 0;
		}
		bossIsInvincible = 0;
		bossShieldBreakTimer = 0;
		shieldBreakEffectTimer = 0;
		bossPhaseTransitionActive = 0;
		bossPhaseTransitionTimer = 0;
		bossPhaseTransitionCounter = 0;
		bossPhaseTransitionInterval = 24;
		bossTransitionVisualPhase = phase;
		bossTransitionDirection = 1.0f;
		gameSpeed = 1.0f;
		slowMotionTimer = 0;
		bossDeathTimer = 0;
		bossDeathSlowCounter = 0.0f;

		bossX = 960.0f;
		bossY = 295.0f;
		bossSpeedX = (phase == 1) ? 6.0f : (phase == 2) ? 9.0f : 11.0f;
		bossTrailTimer = 0;

		// 攻撃の状態
		bossState = 0;
		bossAttackTimer = (phase == 1) ? 180 : 60;
		bossAuraRadius = 0.0f;
		bossAuraAlpha = 0.0f;
		bossChargeVelocityX = 0.0f;
		bossChargeVelocityY = 0.0f;
		bossRotationAngle = 0.0f;
		bossSpinTimer = 0;
		ufoMoveTimer = 0;
		bossSweepDirection = 1.0f;
		bossPatternIndex = -1;   // -1 = まだ攻撃していない（最初の攻撃もランダム）
		bossAfterBigAttack = 0;
		bossChainLeft = 0;
		bossIsCloneCharge = 0;
		bossCloneBombCount = 0;
		bossSummonTimer = 0;
		bossSummonCount = 0;
		bombDropTimer = 0;
		afterImageTimer = 0;

		// 大技（使用済みフラグ）。回転レーザーは第1形態だけ
		bossRotLaserUsed = (phase == 1) ? 0 : 1;
		bossRotLaserTimer = 0;
		bossRotLaserHit = 0;
		bossCrossUsed = 0;
		bossBlastUsed = 0;
		bossBeamUsed = 0;
		bossReflectUsed = 0;
		reflectActiveCount = 0;
		bossBigTimer = 0;
		bossBigHit = 0;

		// 溜め技
		if (tameVoice != -1) { Novice::StopAudio(tameVoice); tameVoice = -1; }
		if (megaBeamVoice != -1) { Novice::StopAudio(megaBeamVoice); megaBeamVoice = -1; }
		if (nagarezaVoice != -1) { Novice::StopAudio(nagarezaVoice); nagarezaVoice = -1; }
		megaLaserState = 0;
		megaLaserTimer = 0;

		for (int megaGatherResetIndex = 0; megaGatherResetIndex < kMaxMegaGather; megaGatherResetIndex++) {
			megaGather[megaGatherResetIndex].isExist = 0;
		}

		for (int megaGatherAllyResetIndex = 0; megaGatherAllyResetIndex < kMaxMegaGatherAllies; megaGatherAllyResetIndex++) {
			megaGatherAllies[megaGatherAllyResetIndex].isExist = 0;
		}

		// プレイヤーのHPとスタミナ
		playerHp = kPlayerMaxHp;
		playerHpShown = (float)kPlayerMaxHp;
		playerInvincibleTimer = 0;
		playerHealTimer = 0;
		playerHealFlashTimer = 0;
		isPlayerDead = 0;
		playerDeadTimer = 0;
		stamina = kStaminaMax;
		staminaRegenTimer = 0;
		staminaFlashTimer = 0;

		// プレイヤー
		playerX = 960.0f;
		playerY = 901.0f;
		playerAngle = -1.5708f;
		dashStunTimer = 0;
		dashMoveTimer = 0;
		dashCooldown = 0;
		dashCount = 0;
		isAttacking = 0;
		attackTimer = 0;
		currentAttackIndex = 0;
		currentFrame = 0;
		isCurrentFrameCount = 0;
		boxCount = 0;
		lineCount = 0;

		// 演出
		screenShakeTimer = 0;
		screenShakeX = 0;
		screenShakeY = 0;
		vibrationTimer = 0;
		Controller::StopVibration();

		// 画面に残っているものを全部消す
		for (int i = 0; i < kMaxBossClones; i++) { bossClones[i].isExist = 0; }
		for (int i = 0; i < kMaxSummons; i++) { summons[i].isExist = 0; }
		for (int i = 0; i < kMaxBombs; i++) { bombs[i].isExist = 0; bombs[i].isGlitch = 0; bombs[i].isGrowExplosion = 0; bombs[i].isHideBody = 0; }
		for (int i = 0; i < kMaxAfterImages; i++) { afterImages[i].isExist = 0; }
		for (int i = 0; i < kMaxSparks; i++) { sparks[i].isExist = 0; }
		for (int i = 0; i < kMaxMagicCircles; i++) { magicCircles[i].isExist = 0; }
		for (int i = 0; i < kMaxHitBursts; i++) { hitBursts[i].isExist = 0; }
		for (int i = 0; i < kMaxBossExplosions; i++) { bossExplosions[i].isExist = 0; }
		for (int i = 0; i < kMaxBossExplosionParticles; i++) { bossExplosionParticles[i].isExist = 0; }
		for (int i = 0; i < kMaxGlitchParticles; i++) { glitchParticles[i].isExist = 0; }
		for (int i = 0; i < kMaxAllyBullets; i++) { allyBullets[i].isExist = 0; }
		for (int i = 0; i < kMaxLines; i++) { lines[i].isExist = 0; }
		for (int i = 0; i < kMaxDamagePopups; i++) { damagePopups[i].isExist = 0; }

		for (int i = 0; i < kMaxBoxes; i++) {
			boxes[i].isExist = 0;
			boxes[i].delay = 0;
			diamonds[i].isExist = 0;
			diamonds[i].openSize = 0.0f;
			beams[i].isShot = 0;
			lasers[i].isShot = 0;
			lasers[i].length = 0.0f;
			lasers[i].timer = 100;
			lasers[i].sparkMade = 0;
			lasers[i].shakeMade = 0;
		}
		};

	// ボスの爆発パーティクルを出す（中心の位置、数、いちばん速いスピード）
	auto spawnBossDeathParticles = [&](float centerX, float centerY, int count, float maxSpeed) {

		const unsigned int deathColors[4] = { 0xFF8800FF, 0xFFDD33FF, 0xFFFFFFFF, 0xFF3300FF };

		for (int spawnCount = 0; spawnCount < count; spawnCount++) {

			for (int particleIndex = 0; particleIndex < kMaxBossExplosionParticles; particleIndex++) {

				if (!bossExplosionParticles[particleIndex].isExist) {

					float angle = (float)(rand() % 628) / 100.0f;
					float speed = maxSpeed * (0.3f + 0.7f * (float)(rand() % 100) / 100.0f);

					bossExplosionParticles[particleIndex].isExist = 1;
					bossExplosionParticles[particleIndex].x = centerX;
					bossExplosionParticles[particleIndex].y = centerY;
					bossExplosionParticles[particleIndex].velocityX = cosf(angle) * speed;
					bossExplosionParticles[particleIndex].velocityY = sinf(angle) * speed;
					bossExplosionParticles[particleIndex].radius = 6.0f + (float)(rand() % 9);
					bossExplosionParticles[particleIndex].size = 3.0f + (float)(rand() % 3);
					bossExplosionParticles[particleIndex].life = 40 + rand() % 40;
					bossExplosionParticles[particleIndex].color = deathColors[rand() % 4];
					break;
				}
			}
		}
		};

	// ボスの爆発の輪を1つ出す
	auto spawnBossDeathRing = [&](float centerX, float centerY) {

		for (int ringIndex = 0; ringIndex < kMaxBossExplosions; ringIndex++) {

			if (!bossExplosions[ringIndex].isExist) {

				bossExplosions[ringIndex].isExist = 1;
				bossExplosions[ringIndex].x = centerX;
				bossExplosions[ringIndex].y = centerY;
				bossExplosions[ringIndex].radius = 10.0f;
				bossExplosions[ringIndex].life = 24;
				bossExplosions[ringIndex].chainMade = 1;
				bossExplosions[ringIndex].generation = 0;
				break;
			}
		}
		};

	// 指定した形態のボス戦へスキップする（集めた仲間はそのまま連れて行く）
	auto skipToBossPhase = [&](int phase) {

		resetBossFight(phase);

		scene = kSceneBoss;

		// チュートリアルの追加状態をリセット
		tutorialAllyAcquired = 0;
		switchControllerTimer = 0;
		switchControllerFrame = 0;

		// 形態に合わせたBGMを流す（第3形態は第3形態の音楽、それ以外は今までの音楽）
		bossBgmFadeTimer = 0;

		if (bossBgm3Voice != -1) {
			Novice::StopAudio(bossBgm3Voice);
			bossBgm3Voice = -1;
		}

		if (phase == 3) {
			if (bossBgmVoice != -1) {
				Novice::StopAudio(bossBgmVoice);
				bossBgmVoice = -1;
			}
			bossBgm3Voice = Novice::PlayAudio(bossBgm3, 1, 0.5f);

			// 背景が猛スピードで流れる前に、説明画像を見せる
			setumeiPage = 1;
			setumeiClosing = 0;
			setumeiWait = 20;
			setumeiTimer = 0;
		}
		else {
			if (bossBgmVoice == -1 || !Novice::IsPlayingAudio(bossBgmVoice)) {
				bossBgmVoice = Novice::PlayAudio(bossBgm, 1, 0.5f);
			}
			else {
				Novice::SetAudioVolume(bossBgmVoice, 0.5f);
			}
		}

		// 仲間をプレイヤーの後ろに並べ直す
		resetFollow(playerX, playerY);

		int skipAllyTotal = 0;

		for (int i = 0; i < kMaxStageEnemies; i++) {
			if (stageEnemies[i].isExist && stageEnemies[i].isAlly) {
				skipAllyTotal++;
			}
		}

		int skipAllyIndex = 0;

		for (int i = 0; i < kMaxStageEnemies; i++) {

			if (stageEnemies[i].isExist && stageEnemies[i].isAlly) {

				float skipSlotX = 0.0f;
				float skipSlotY = 0.0f;
				getAllySlot(skipAllyIndex, skipAllyTotal, playerX, playerY, skipSlotX, skipSlotY);

				stageEnemies[i].x = skipSlotX;
				stageEnemies[i].y = skipSlotY;
				stageEnemies[i].shootTimer = 20 + rand() % 60;

				skipAllyIndex++;
			}
		}
		};

	// 敵集めのステージに戻す（敵は全員もとの野生・集める前の状態に戻る）
	auto skipToStage = [&]() {

		// 次のプレイでは、また切り替えの案内を出す
		hasSwitchedAttack = 0;

		// ボス戦は第1形態の開始状態に戻しておく（扉から入り直せるように）
		resetBossFight(1);

		scene = kSceneTitle;
		titleTimer = 0;
		titleStartTimer = 0;

		// BGMを止める
		if (bossBgmVoice != -1) {
			Novice::StopAudio(bossBgmVoice);
			bossBgmVoice = -1;
		}
		if (bossBgm3Voice != -1) {
			Novice::StopAudio(bossBgm3Voice);
			bossBgm3Voice = -1;
		}
		bossBgmFadeTimer = 0;

		// ステージのプレイヤー
		stagePlayerX = 960.0f;
		stagePlayerY = 1000.0f;

		// 呼びかけ・エイム
		callTimer = 0;
		callCooldown = 0;
		callRadius = 0.0f;
		isAiming = 0;
		preAiming = 0;
		aimDirX = 0.0f;
		aimDirY = -1.0f;

		allyCount = 0;
		followTimer = 0;
		resetFollow(stagePlayerX, stagePlayerY);

		// 赤い敵（野生）を配り直す
		for (int i = 0; i < kMaxStageEnemies; i++) {

			stageEnemies[i].x = 100.0f + (float)(rand() % 1720);
			stageEnemies[i].y = 400.0f + (float)(rand() % 500);
			stageEnemies[i].velocityX = 0.0f;
			stageEnemies[i].velocityY = 0.0f;
			stageEnemies[i].wanderTimer = rand() % 60;
			stageEnemies[i].flash = 0;
			stageEnemies[i].shootTimer = 0;
			stageEnemies[i].isAlly = 0;
			stageEnemies[i].isSummonedAlly = 0;
			stageEnemies[i].isExist = 1;
		}

		// 集めちゃダメな敵（紫）も配り直す
		for (int i = 0; i < kMaxBadEnemies; i++) {

			badEnemies[i].x = 100.0f + (float)(rand() % 1720);
			badEnemies[i].y = 400.0f + (float)(rand() % 500);
			badEnemies[i].velocityX = 0.0f;
			badEnemies[i].velocityY = 0.0f;
			badEnemies[i].wanderTimer = rand() % 60;
			badEnemies[i].isCollected = 0;
			badEnemies[i].bombTimer = 0;
			badEnemies[i].isExist = 1;
		}

		for (int i = 0; i < kMaxSmallExplosions; i++) {
			smallExplosions[i].isExist = 0;
		}
		};

	// ドット文字を描く（ボタンとゲームクリア用。S, T, A, R, G, M, E, C, L, P, Y, U, I, O だけ）
	auto drawPixelText = [&](const char* text, int textX, int textY, int pixelSize, unsigned int color) {

		int cursorX = textX;

		for (int charIndex = 0; text[charIndex] != '\0'; charIndex++) {

			char ch = text[charIndex];
			int glyph = -1;

			if (ch == 'S') {
				glyph = 0;
			}
			else if (ch == 'T') {
				glyph = 1;
			}
			else if (ch == 'A') {
				glyph = 2;
			}
			else if (ch == 'R') {
				glyph = 3;
			}
			else if (ch == 'G') {
				glyph = 4;
			}
			else if (ch == 'M') {
				glyph = 5;
			}
			else if (ch == 'E') {
				glyph = 6;
			}
			else if (ch == 'C') {
				glyph = 7;
			}
			else if (ch == 'L') {
				glyph = 8;
			}
			else if (ch == 'P') {
				glyph = 9;
			}
			else if (ch == 'Y') {
				glyph = 10;
			}
			else if (ch == 'U') {
				glyph = 11;
			}
			else if (ch == 'I') {
				glyph = 12;
			}
			else if (ch == 'O') {
				glyph = 13;
			}

			if (glyph >= 0) {

				for (int row = 0; row < 7; row++) {

					for (int col = 0; col < 5; col++) {

						if (kPixelFont[glyph][row] & (0x10 >> col)) {
							Novice::DrawBox(
								cursorX + col * pixelSize,
								textY + row * pixelSize,
								pixelSize,
								pixelSize,
								0.0f,
								color,
								kFillModeSolid
							);
						}
					}
				}
			}

			cursorX += 6 * pixelSize;
		}
		};

	// ウィンドウの×ボタンが押されるまでループ
	while (Novice::ProcessMessage() == 0) {

		// 第3形態を倒した演出のスローモーション：決まった割合のフレームだけ進める（それ以外は前の画面のまま止める）
		if (scene == kSceneBoss && bossDeathTimer > 0 && bossDeathTimer < kBossDeathSlowFrames) {

			bossDeathSlowCounter += kBossDeathSlowRate;

			if (bossDeathSlowCounter < 1.0f) {
				std::this_thread::sleep_for(std::chrono::milliseconds(16));
				continue;
			}

			bossDeathSlowCounter -= 1.0f;
		}

		// フレームの開始
		Novice::BeginFrame();

		// 星空の更新
		if (scene == kSceneTitle || scene == kSceneClear) {

			// 遠くの星を更新
			UpdateStarLayer(starLayers[0]);

			// 中間の星を更新
			UpdateStarLayer(starLayers[1]);

			// 近くの星を更新
			UpdateStarLayer(starLayers[2]);
		}

		Controller::Update();

		// 振動タイマーの減衰
		if (vibrationTimer > 0) {
			vibrationTimer--;
			if (vibrationTimer == 0) {
				Controller::StopVibration();
			}
		}

		// 画面シェイク更新
		if (screenShakeTimer > 0) {
			screenShakeX = rand() % 7 - 3;
			screenShakeY = rand() % 7 - 3;
			screenShakeTimer--;
		}
		else {
			screenShakeX = 0;
			screenShakeY = 0;
		}

		// 背景スクロール更新（1180まで進んだら0に戻してループ）
		// 第3形態に入ってからの時間を数える（第3形態じゃなくなったら0に戻る）
		if (setumeiPage > 0) {
			// 説明画像を出している間は、背景の演出を始めない
		}
		else if (scene == kSceneBoss && bossPhase == 3) {
			bg3Timer++;
		}
		else {
			bg3Timer = 0;
		}

		float backgroundScrollSpeed = kBackgroundScrollSpeed;

		// 第3形態に入った直後は、背景がどんどん速く流れる
		if (bg3Timer > 0 && bg3Timer <= kBg3FastFrames) {
			float fastRate = (float)bg3Timer / (float)kBg3FastFrames;
			backgroundScrollSpeed += fastRate * fastRate * kBg3MaxScrollSpeed;
		}

		backgroundScrollY += backgroundScrollSpeed;
		if (backgroundScrollY >= 1180.0f) {
			backgroundScrollY -= 1180.0f;
		}

		// 背景の目は、いつもプレイヤーのほうを見る（見る先がプレイヤーをなめらかに追いかける）
		if (bg3Timer == 1) {
			bg3EyeTargetX = playerX;
			bg3EyeTargetY = playerY;
		}

		if (bg3Timer > 0) {
			bg3EyeTargetX += (playerX - bg3EyeTargetX) * 0.15f;
			bg3EyeTargetY += (playerY - bg3EyeTargetY) * 0.15f;
		}

		// 背景の目のまばたきと、目の色の切り替え
		if (bg3Timer == 1) {

			// 第3形態に入った最初は、lris.png の目で開く
			bg3IrisIndex = 0;
			bg3BlinkTimer = -1;
			bg3NextBlink = kBg3BlinkIntervalMin + rand() % (kBg3BlinkIntervalMax - kBg3BlinkIntervalMin + 1);
		}
		else if (bg3Timer > kBg3EyeStart + kBg3EyeOpenFrames) {

			// 目が開ききったあとだけ、まばたきする
			if (bg3BlinkTimer < 0) {

				bg3NextBlink--;

				if (bg3NextBlink <= 0) {
					bg3BlinkTimer = 0;

					// 今回のまばたきの速さと、閉じている長さを決める
					bg3BlinkFrames = (kBg3BlinkHalfMin + rand() % (kBg3BlinkHalfMax - kBg3BlinkHalfMin + 1)) * 2;
					bg3BlinkHoldFrames = kBg3BlinkHoldMin + rand() % (kBg3BlinkHoldMax - kBg3BlinkHoldMin + 1);
				}
			}
			else {

				bg3BlinkTimer++;

				// 完全に閉じた瞬間に、目の色をランダムで変える（黒目が出やすい。同じ色が続くこともある）
				if (bg3BlinkTimer == bg3BlinkFrames / 2) {

					int eyeRoll = rand() % 100;

					if (eyeRoll < kBg3BlackEyeRate) {
						bg3IrisIndex = 0;   // 黒目
					}
					else {
						bg3IrisIndex = 1 + rand() % 2;   // 1:赤目 2:青目
					}
				}

				// まばたきが終わったら、次のまばたきまでのタイミングをランダムに決める
				if (bg3BlinkTimer >= bg3BlinkFrames + bg3BlinkHoldFrames) {
					bg3BlinkTimer = -1;
					bg3NextBlink = kBg3BlinkIntervalMin + rand() % (kBg3BlinkIntervalMax - kBg3BlinkIntervalMin + 1);
				}
			}
		}

		// 赤目が開いているか（完全に閉じている間は含めない）
		bool isEyeClosed = bg3BlinkTimer >= bg3BlinkFrames / 2 && bg3BlinkTimer < bg3BlinkFrames / 2 + bg3BlinkHoldFrames;
		bool isRedEyeOpen = bg3Timer > kBg3EyeStart + kBg3EyeOpenFrames && bg3IrisIndex == 1 && !isEyeClosed;
		bool isBlueEyeOpen = bg3Timer > kBg3EyeStart + kBg3EyeOpenFrames && bg3IrisIndex == 2 && !isEyeClosed;

		// キー入力を受け取る
		memcpy(preKeys, keys, 256);
		Novice::GetHitKeyStateAll(keys);

		// SHIFTキーでスキップ（押すたびに：第2形態 → 第3形態 → 敵集め → 第2形態 → …）
		if (scene != kSceneTitle && scene != kSceneClear && ((keys[DIK_LSHIFT] && !preKeys[DIK_LSHIFT]) || (keys[DIK_RSHIFT] && !preKeys[DIK_RSHIFT]))) {

			if (scene == kSceneStage || bossPhase < 2) {
				skipToBossPhase(2);
			}
			else if (bossPhase == 2) {
				skipToBossPhase(3);
			}
			else {
				skipToStage();
			}
		}

		// ==============================
		// 第3形態に入る前の説明画像（スペースキー / コントローラーのAボタンで次へ）
		// ==============================
		if (scene == kSceneBoss && setumeiPage > 0) {

			setumeiTimer++;

			if (setumeiClosing) {
				// 閉じたボタンを押したフレームはゲームを動かさなかったので、ここからゲームに戻る
				setumeiClosing = 0;
				setumeiPage = 0;
			}
			else if (setumeiWait > 0) {
				setumeiWait--;
			}
			else if ((keys[DIK_SPACE] && !preKeys[DIK_SPACE]) ||
				Controller::IsPressed(kPadButton10)) {

				setumeiPage++;
				setumeiWait = 10;

				// 最後のページを見終わったら、ゲームに戻る（ボタンを押したこのフレームは、ダッシュなどが反応しないように最後のページのまま止める）
				if (setumeiPage > kSetumeiPageCount) {
					setumeiPage = kSetumeiPageCount;
					setumeiClosing = 1;
				}
			}
		}

		if (scene == kSceneBoss && setumeiPage > 0) {

			// --- 描画処理 ---
			drawBossBackground();
			Novice::DrawBox(0, 0, 1920, 1180, 0.0f, 0x000000A0, kFillModeSolid);

			// 説明の画像（256×128を4倍にして、画面の真ん中あたりに出す）
			const int kSetumeiScale = 4;
			const int kSetumeiImageWidth = 256 * kSetumeiScale;
			const int kSetumeiImageHeight = 128 * kSetumeiScale;
			int setumeiImageX = (1920 - kSetumeiImageWidth) / 2;
			int setumeiImageY = 240;

			Novice::DrawSprite(setumeiImageX, setumeiImageY, setumeiTextures[setumeiPage - 1], (float)kSetumeiScale, (float)kSetumeiScale, 0.0f, 0xFFFFFFFF);

			// 今が何枚目か（丸が5個。今のページだけ白く塗る）
			for (int dotIndex = 0; dotIndex < kSetumeiPageCount; dotIndex++) {

				int dotX = 960 + (dotIndex - kSetumeiPageCount / 2) * 44;
				int dotY = setumeiImageY + kSetumeiImageHeight + 50;

				if (dotIndex == setumeiPage - 1) {
					Novice::DrawEllipse(dotX, dotY, 12, 12, 0.0f, 0xFFFFFFFF, kFillModeSolid);
				}
				else {
					Novice::DrawEllipse(dotX, dotY, 12, 12, 0.0f, 0xFFFFFF88, kFillModeWireFrame);
				}
			}

			// 次へ進む操作：[SPACE] OR (A) ▶
			const int kPromptPixel = 6;
			const int kPromptTextHeight = 7 * kPromptPixel;
			int promptY = setumeiImageY + kSetumeiImageHeight + 110;
			int promptX = 699;

			// キーボード（SPACEキー）
			const int kSpaceKeyWidth = 214;
			const int kPromptHeight = 82;
			Novice::DrawBox(promptX, promptY, kSpaceKeyWidth, kPromptHeight, 0.0f, 0xFFFFFFFF, kFillModeWireFrame);
			drawPixelText("SPACE", promptX + 20, promptY + (kPromptHeight - kPromptTextHeight) / 2, kPromptPixel, 0xFFFFFFFF);

			// 「または」
			int orX = promptX + kSpaceKeyWidth + 40;
			drawPixelText("OR", orX, promptY + (kPromptHeight - kPromptTextHeight) / 2, kPromptPixel, 0xAAAAAAFF);

			// コントローラー（Aボタン）
			int buttonCenterX = orX + 66 + 40 + kPromptHeight / 2;
			int buttonCenterY = promptY + kPromptHeight / 2;
			Novice::DrawEllipse(buttonCenterX, buttonCenterY, kPromptHeight / 2, kPromptHeight / 2, 0.0f, 0xFFFFFFFF, kFillModeWireFrame);
			drawPixelText("A", buttonCenterX - 15, buttonCenterY - kPromptTextHeight / 2, kPromptPixel, 0xFFFFFFFF);

			// 次へ進む矢印（ゆっくり点滅）
			float promptPulse = 0.5f + 0.5f * sinf((float)setumeiTimer * 0.12f);
			unsigned int arrowColor = 0xFFFFFF00 | (unsigned int)(80.0f + 175.0f * promptPulse);
			int arrowX = buttonCenterX + kPromptHeight / 2 + 40;
			Novice::DrawTriangle(arrowX, buttonCenterY - 22, arrowX, buttonCenterY + 22, arrowX + 38, buttonCenterY, arrowColor, kFillModeSolid);

			// フレームの終了
			Novice::EndFrame();

			// ESCキーが押されたらループを抜ける
			if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
				break;
			}

			continue;
		}

		// やられたら、少しだけ間をおいてから敵集めに戻る
		if (isPlayerDead) {

			playerDeadTimer++;

			if (playerDeadTimer >= kPlayerDeadFrames) {
				skipToStage();
			}
		}

		// ==============================
		// タイトル画面の処理
		// ==============================
		if (scene == kSceneTitle) {

			// --- 更新処理 ---
			titleTimer++;

			// スタートボタン：キーボード（ENTER / SPACE）とコントローラー（Aボタン / STARTボタン）で押せる
			int titleDecide = 0;

			if ((keys[DIK_RETURN] && !preKeys[DIK_RETURN]) ||
				(keys[DIK_SPACE] && !preKeys[DIK_SPACE]) ||
				Controller::IsPressed(kPadButton10) ||
				Controller::IsPressed(kPadButton4)) {
				titleDecide = 1;
			}

			if (titleStartTimer == 0) {

				// 上下でボタンを選ぶ（W / S、↑ / ↓、コントローラーの十字キー）
				if ((keys[DIK_UP] && !preKeys[DIK_UP]) ||
					(keys[DIK_W] && !preKeys[DIK_W]) ||
					Controller::IsPressed(kPadButton0)) {
					titleSelect = 0;
				}

				if ((keys[DIK_DOWN] && !preKeys[DIK_DOWN]) ||
					(keys[DIK_S] && !preKeys[DIK_S]) ||
					Controller::IsPressed(kPadButton1)) {
					titleSelect = 1;
				}

				if (titleDecide) {
					titleChosen = titleSelect;
					titleStartTimer = kTitleStartFrames;

					// 押した手ごたえ（コントローラーが少し振動する）
					Controller::SetVibration(30000, 30000);
					vibrationTimer = 8;
				}
			}
			else {

				titleStartTimer--;

				// 点滅が終わったら、選んだほうを始める（PLAY = チュートリアルなしで第1形態のボス戦、TUTORIAL = チュートリアル）
				if (titleStartTimer == 0) {

					if (titleChosen == 0) {

						// 仲間が残っていたら消す
						for (int titlePlayAllyIndex = 0; titlePlayAllyIndex < kMaxStageEnemies; titlePlayAllyIndex++) {
							if (stageEnemies[titlePlayAllyIndex].isExist && stageEnemies[titlePlayAllyIndex].isAlly) {
								stageEnemies[titlePlayAllyIndex].isExist = 0;
								stageEnemies[titlePlayAllyIndex].isAlly = 0;
							}
						}

						// ボス戦の開始時は弾スタートにする
						attackType = 1;

						skipToBossPhase(1);

						// 第1形態は、少し何も起きないあと、ワープから出てくる（音楽は、ボスが出てくるときに流す）
						bossWarpTimer = 1;

						if (bossBgmVoice != -1) {
							Novice::StopAudio(bossBgmVoice);
							bossBgmVoice = -1;
						}
					}
					else {
						// チュートリアルに入るたび、必ず最初からやり直す
						tutorialMoveUp = 0;
						tutorialMoveDown = 0;
						tutorialMoveLeft = 0;
						tutorialMoveRight = 0;
						tutorialDashComplete = 0;
						tutorialAllyAcquired = 0;
						tutorialStep = 0;
						tutorialDashTimer = 0;
						tutorialDashStunTimer = 0;
						tutorialDashStartX = 0.0f;
						tutorialDashStartY = 0.0f;
						tutorialDashTargetX = 0.0f;
						tutorialDashTargetY = 0.0f;
						tutorialDashCount = 0;
						tutorialSquareCenterX = 0.0f;
						tutorialSquareCenterY = 0.0f;
						tutorialAttackTimer = 0;
						tutorialShotIndex = 0;
						dashControllerFrame = 0;
						dashControllerTimer = 0;
						controllerAnimationTimer = 0;
						controllerAnimationFrame = 0;
						switchControllerTimer = 0;
						switchControllerFrame = 0;
						stagePlayerX = 960.0f;
						stagePlayerY = 1000.0f;
						playerAngle = -1.5708f;
						attackType = 1;
						isAttacking = 0;
						attackTimer = 0;
						currentAttackIndex = 0;
						boxCount = 0;
						lineCount = 0;

						// 前回のチュートリアルで残った砲台・弾・軌道を消す
						for (int tutorialResetIndex = 0; tutorialResetIndex < kMaxLines; tutorialResetIndex++) {
							lines[tutorialResetIndex].isExist = 0;
						}
						for (int tutorialResetIndex = 0; tutorialResetIndex < kMaxBoxes; tutorialResetIndex++) {
							boxes[tutorialResetIndex].isExist = 0;
							boxes[tutorialResetIndex].delay = 0;
							diamonds[tutorialResetIndex].isExist = 0;
							diamonds[tutorialResetIndex].openSize = 0.0f;
							beams[tutorialResetIndex].isShot = 0;
						}
						for (int tutorialResetIndex = 0; tutorialResetIndex < kMaxPlayerAfterImages; tutorialResetIndex++) {
							afterImages[tutorialResetIndex].isExist = 0;
						}
						for (int tutorialResetIndex = 0; tutorialResetIndex < kMaxStageEnemies; tutorialResetIndex++) {
							if (stageEnemies[tutorialResetIndex].isAlly) {
								stageEnemies[tutorialResetIndex].isExist = 0;
								stageEnemies[tutorialResetIndex].isAlly = 0;
							}
						}

						scene = kSceneTutorial;
					}
				}
			}

			// --- 描画処理 ---

			// 背景
			// 背景（黒＋星空）
			Novice::DrawBox(0, 0, 1920, 1180, 0.0f, BLACK, kFillModeSolid);

			// 遠くの星を描画
			DrawStarLayer(starLayers[0]);

			// 中間の星を描画
			DrawStarLayer(starLayers[1]);

			// 近くの星を描画
			DrawStarLayer(starLayers[2]);

			// スタートボタン
			const int kButtonWidth = 520;
			const int kButtonHeight = 120;
			const int kButtonX = (1920 - kButtonWidth) / 2;
			const int kButtonY = (1180 - kButtonHeight) / 2 + 60;   // 真ん中より少し下

			// タイトルの文字（スタートボタンの少し上、横は真ん中）
			// 画像は 1920×600 が10コマ（横5コマ×縦2段）の連番画像。文字は各コマの上から417pxあたりまで
			const int kTitleLogoFrameWidth = 1920;
			const int kTitleLogoFrameHeight = 600;
			const int kTitleLogoColumns = 5;
			const int kTitleLogoRows = 2;
			const int kTitleLogoFrameCount = 10;
			const int kTitleLogoFrameInterval = 6;   // 何フレームごとにコマを切り替えるか（小さいほど速い）
			const int kTitleLogoTextBottom = 417;    // コマの中で、文字の一番下の位置
			const int kTitleLogoGap = 40;            // スタートボタンとの間のすき間

			int titleLogoFrame = (titleTimer / kTitleLogoFrameInterval) % kTitleLogoFrameCount;

			Novice::DrawSpriteRect(
				(1920 - kTitleLogoFrameWidth) / 2,
				kButtonY - kTitleLogoGap - kTitleLogoTextBottom,
				(titleLogoFrame % kTitleLogoColumns) * kTitleLogoFrameWidth,
				(titleLogoFrame / kTitleLogoColumns) * kTitleLogoFrameHeight,
				kTitleLogoFrameWidth,
				kTitleLogoFrameHeight,
				titleLogoTexture,
				1.0f / (float)kTitleLogoColumns,
				1.0f / (float)kTitleLogoRows,
				0.0f,
				0xFFFFFFFF
			);

			float buttonPulse = 0.5f + 0.5f * sinf((float)titleTimer * 0.1f);

			// ボタンは2つ（上：PLAY、下：TUTORIAL）。選んでいるほうだけ明るく光る
			const int kButtonGap = 30;   // ボタンとボタンの間のすき間
			const int kStartPixel = 8;
			const char* kButtonLabels[2] = { "PLAY", "TUTORIAL" };

			for (int titleButtonIndex = 0; titleButtonIndex < 2; titleButtonIndex++) {

				int titleButtonY = kButtonY + titleButtonIndex * (kButtonHeight + kButtonGap);
				int isSelectedButton = (titleButtonIndex == titleSelect);

				unsigned int buttonFillColor = 0x66DDFF00 | 0x28;
				unsigned int buttonLineColor = 0x66DDFF88;
				unsigned int buttonTextColor = 0xAAAAAAFF;

				if (isSelectedButton) {
					buttonFillColor = 0x66DDFF00 | (unsigned int)(60.0f + 60.0f * buttonPulse);
					buttonLineColor = 0x66DDFFFF;
					buttonTextColor = 0xFFFFFFFF;

					// 押した瞬間は、ボタンが点滅する
					if (titleStartTimer > 0) {
						buttonFillColor = ((titleStartTimer / 3) % 2 == 0) ? 0xFFFFFFFF : 0x2266AAFF;
					}
				}

				Novice::DrawBox(kButtonX, titleButtonY, kButtonWidth, kButtonHeight, 0.0f, buttonFillColor, kFillModeSolid);
				Novice::DrawBox(kButtonX, titleButtonY, kButtonWidth, kButtonHeight, 0.0f, buttonLineColor, kFillModeWireFrame);

				// 選んでいるボタンには、左に三角（▶）を出す
				if (isSelectedButton) {
					int arrowX = kButtonX - 60 + (int)(8.0f * buttonPulse);
					int arrowY = titleButtonY + kButtonHeight / 2;
					Novice::DrawTriangle(arrowX, arrowY - 22, arrowX, arrowY + 22, arrowX + 38, arrowY, 0x66DDFFFF, kFillModeSolid);
				}

				int labelLength = 0;
				while (kButtonLabels[titleButtonIndex][labelLength] != '\0') {
					labelLength++;
				}

				int labelWidth = labelLength * 6 * kStartPixel - kStartPixel;

				drawPixelText(kButtonLabels[titleButtonIndex], (1920 - labelWidth) / 2, titleButtonY + (kButtonHeight - 7 * kStartPixel) / 2, kStartPixel, buttonTextColor);
			}

			// 2つ目のボタンの下に「PRESS ENTER OR A」の画像（横は真ん中）
			const int kPressImageWidth = 1160;
			const int kPressImageGap = 30;   // ボタンとの間のすき間

			int pressImageY = kButtonY + (kButtonHeight + kButtonGap) + kButtonHeight + kPressImageGap;

			Novice::DrawSprite(
				(1920 - kPressImageWidth) / 2,
				pressImageY,
				pressTexture,
				1.0f,
				1.0f,
				0.0f,
				0xFFFFFFFF
			);

			// 操作の説明

			// フレームの終了
			Novice::EndFrame();

			// ESCキーが押されたらループを抜ける
			if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
				break;
			}

			continue;
		}

		// ==============================
		// ゲームクリア画面の処理
		// ==============================
		if (scene == kSceneClear) {

			// --- 更新処理 ---
			clearTimer++;

			// 少ししてから、ENTER / SPACE / コントローラー（Aボタン / STARTボタン）でタイトルに戻れる
			const int kClearWaitFrames = 90;

			if (clearTimer >= kClearWaitFrames &&
				((keys[DIK_RETURN] && !preKeys[DIK_RETURN]) ||
					(keys[DIK_SPACE] && !preKeys[DIK_SPACE]) ||
					Controller::IsPressed(kPadButton10) ||
					Controller::IsPressed(kPadButton4))) {

				scene = kSceneTitle;
				titleTimer = 0;
				titleStartTimer = 0;
			}

			// --- 描画処理 ---
			Novice::DrawBox(0, 0, 1920, 1180, 0.0f, BLACK, kFillModeSolid);

			DrawStarLayer(starLayers[0]);
			DrawStarLayer(starLayers[1]);
			DrawStarLayer(starLayers[2]);

			// GAME CLEAR の文字（だんだん濃くなる）
			const int kClearPixel = 14;
			int clearTextWidth = 10 * 6 * kClearPixel - kClearPixel;

			int clearAlpha = clearTimer * 255 / 60;

			if (clearAlpha > 255) {
				clearAlpha = 255;
			}

			drawPixelText("GAME CLEAR", (1920 - clearTextWidth) / 2, 430, kClearPixel, 0x66DDFF00 | (unsigned int)clearAlpha);

			// 戻れるようになったら「PRESS ENTER OR A」の画像を出す
			if (clearTimer >= kClearWaitFrames) {

				Novice::DrawSprite((1920 - 1160) / 2, 700, pressTexture, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF);
			}

			// フレームの終了
			Novice::EndFrame();

			// ESCキーが押されたらループを抜ける
			if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
				break;
			}

			continue;
		}

		// ==============================
// チュートリアル画面の処理
// ==============================
		if (scene == kSceneTutorial) {

			// ==============================
// プレイヤーの移動処理
// ==============================

// 入力方向
			float tutorialMoveX = Controller::GetLeftStickX();
			float tutorialMoveY = Controller::GetLeftStickY();

			// コントローラーの十字キー
			if (Controller::IsDown(kPadButton0)) tutorialMoveY -= 1.0f;
			if (Controller::IsDown(kPadButton1)) tutorialMoveY += 1.0f;
			if (Controller::IsDown(kPadButton2)) tutorialMoveX -= 1.0f;
			if (Controller::IsDown(kPadButton3)) tutorialMoveX += 1.0f;

			// キーボード
			if (keys[DIK_W]) tutorialMoveY -= 1.0f;
			if (keys[DIK_S]) tutorialMoveY += 1.0f;
			if (keys[DIK_A]) tutorialMoveX -= 1.0f;
			if (keys[DIK_D]) tutorialMoveX += 1.0f;

			// ==============================
// 4方向の移動をチェック
// ==============================

// 上
			if (tutorialMoveY < -0.3f) {
				tutorialMoveUp = 1;
			}

			// 下
			if (tutorialMoveY > 0.3f) {
				tutorialMoveDown = 1;
			}

			// 左
			if (tutorialMoveX < -0.3f) {
				tutorialMoveLeft = 1;
			}

			// 右
			if (tutorialMoveX > 0.3f) {
				tutorialMoveRight = 1;
			}

			// ダッシュ後の硬直時間を減らす
			if (tutorialDashStunTimer > 0) {
				tutorialDashStunTimer--;
			}

			// ==============================
			// プレイヤーの移動
			// ==============================

			float tutorialMoveLength = sqrtf(
				tutorialMoveX * tutorialMoveX +
				tutorialMoveY * tutorialMoveY
			);

			if (tutorialMoveLength > 0.0f &&
				tutorialStep < 3) {

				// プレイヤーの向きを記録
				playerAngle = atan2f(tutorialMoveY, tutorialMoveX);

				if (tutorialDashTimer <= 0 && tutorialDashStunTimer <= 0) {
					stagePlayerX += tutorialMoveX / tutorialMoveLength * kStageSpeed;
					stagePlayerY += tutorialMoveY / tutorialMoveLength * kStageSpeed;
				}
			}

			// ==============================
// 弾の切り替え練習
// ==============================

			if (tutorialStep == 2) {

				// Xボタンで弾を切り替える
				if (Controller::IsPressed(kPadButton12)) {

					attackType = (attackType == 1) ? 2 : 1;

					// 切り替え成功
					tutorialStep = 3;
				}

				// キーボード操作
				if (keys[DIK_1] && !preKeys[DIK_1]) {
					attackType = 1;
					tutorialStep = 3;
				}

				if (keys[DIK_2] && !preKeys[DIK_2]) {
					attackType = 2;
					tutorialStep = 3;
				}
			}

			// ==============================
// ダッシュ開始
// ==============================

			if (tutorialStep == 1 &&
				tutorialDashTimer <= 0 &&
				tutorialDashCount < 4 &&
				((keys[DIK_SPACE] && !preKeys[DIK_SPACE]) ||
					Controller::IsPressed(kPadButton10))) {

				dashControllerFrame = 0;
				dashControllerTimer = 0;

				// ダッシュ開始位置
				tutorialDashStartX = stagePlayerX;
				tutorialDashStartY = stagePlayerY;

				// ダッシュ終了位置
				tutorialDashTargetX =
					stagePlayerX + cosf(playerAngle) * dashDistance;

				tutorialDashTargetY =
					stagePlayerY + sinf(playerAngle) * dashDistance;

				// ひし形砲台の先端をボスのほうへ向ける
				if (!isAttacking) {
					for (int diamondAngleIndex = 0;
						diamondAngleIndex < kMaxBoxes;
						diamondAngleIndex++) {

						if (diamonds[diamondAngleIndex].isExist) {

							float dx = bossX - diamonds[diamondAngleIndex].x;
							float dy = bossY - diamonds[diamondAngleIndex].y;

							diamonds[diamondAngleIndex].angle = atan2f(dy, dx);
						}
					}
				}

				// 画面外に出ないようにする
				if (tutorialDashTargetX < playerRadius)
					tutorialDashTargetX = playerRadius;

				if (tutorialDashTargetX > 1920.0f - playerRadius)
					tutorialDashTargetX = 1920.0f - playerRadius;

				if (tutorialDashTargetY < playerRadius)
					tutorialDashTargetY = playerRadius;

				if (tutorialDashTargetY > 1180.0f - playerRadius)
					tutorialDashTargetY = 1180.0f - playerRadius;

				// ダッシュ開始
				tutorialDashTimer = kDashMoveFrames;

				// プレイヤーの残像を発生させる
				for (int i = 0; i < kMaxPlayerAfterImages; i++) {
					float ratio = (float)i / (kMaxPlayerAfterImages - 1);
					afterImages[i].x = tutorialDashStartX + (tutorialDashTargetX - tutorialDashStartX) * ratio;
					afterImages[i].y = tutorialDashStartY + (tutorialDashTargetY - tutorialDashStartY) * ratio;
					afterImages[i].startX = afterImages[i].x;
					afterImages[i].startY = afterImages[i].y;
					afterImages[i].life = kAfterImageLife;
					afterImages[i].isExist = 1;
				}
			}

			// ==============================
			// ダッシュ中の移動
			// ==============================

			for (int i = 0; i < kMaxPlayerAfterImages; i++) {
				if (afterImages[i].isExist) {
					afterImages[i].life--;
					if (afterImages[i].life <= 0) afterImages[i].isExist = 0;
				}
			}

			if (tutorialDashTimer > 0) {

				tutorialDashTimer--;

				if (tutorialDashTimer > 0) {

					dashControllerTimer++;

					if (dashControllerTimer >= 3) {
						dashControllerTimer = 0;
						dashControllerFrame++;

						if (dashControllerFrame >= 4) {
							dashControllerFrame = 0;
						}
					}
				}

				float t = 1.0f -
					(float)tutorialDashTimer / kDashMoveFrames;

				stagePlayerX =
					tutorialDashStartX +
					(tutorialDashTargetX - tutorialDashStartX) * t;

				stagePlayerY =
					tutorialDashStartY +
					(tutorialDashTargetY - tutorialDashStartY) * t;


				// ダッシュ終了
				if (tutorialDashTimer == 0) {

					stagePlayerX = tutorialDashTargetX;
					stagePlayerY = tutorialDashTargetY;

					tutorialDashComplete = 1;

					tutorialDashStunTimer = kDashStunMax;

					// ダッシュの軌道線を保存
					if (lineCount < kMaxLines) {

						lines[lineCount].startX = tutorialDashStartX;
						lines[lineCount].startY = tutorialDashStartY;

						lines[lineCount].endX = tutorialDashTargetX;
						lines[lineCount].endY = tutorialDashTargetY;

						lines[lineCount].isExist = 1;

						lineCount++;
					}

					// ダッシュ回数を増やす
					tutorialDashCount++;

					// 4回ダッシュしたら四角形を判定
					if (tutorialDashCount >= 4) {

						float squareCenterX = 0.0f;
						float squareCenterY = 0.0f;


						if (detectSquareDash(squareCenterX, squareCenterY)) {

							// 四角形の中心を保存
							tutorialSquareCenterX = squareCenterX;
							tutorialSquareCenterY = squareCenterY;

							// 砲台の数をリセット
							boxCount = 0;

							// 直近4回のダッシュ軌道から砲台を生成
							for (int tutorialLineIndex = 0;
								tutorialLineIndex < 4;
								tutorialLineIndex++) {

								int lineIndex = lineCount - 4 + tutorialLineIndex;

								float startX = lines[lineIndex].startX;
								float startY = lines[lineIndex].startY;

								float endX = lines[lineIndex].endX;
								float endY = lines[lineIndex].endY;

								// 1本の軌道に4つの砲台を配置
								for (int p = 0; p < 4; p++) {

									if (boxCount < kMaxBoxes) {

										float ratio = (float)p / 4.0f;

										float boxX = startX + (endX - startX) * ratio;
										float boxY = startY + (endY - startY) * ratio;

										// 小さな長方形
										boxes[boxCount].x = boxX;
										boxes[boxCount].y = boxY;
										boxes[boxCount].width = 12;
										boxes[boxCount].height = 28;
										boxes[boxCount].color = 0x88FFFFFF;

										// 発射する順番を設定
										boxes[boxCount].delay =
											tutorialLineIndex * 12 + p * 3;

										boxes[boxCount].isExist = 1;

										// ひし形砲台
										diamonds[boxCount].x = boxX;
										diamonds[boxCount].y = boxY;

										// 四角の中心に向ける
										float dx = bossX - boxX;
										float dy = bossY - boxY;

										diamonds[boxCount].angle = atan2f(dy, dx);
										diamonds[boxCount].openSize = 0.0f;
										diamonds[boxCount].isExist = 1;

										boxCount++;
									}
								}
							}


							// 四角形が完成したら、仲間を2体獲得する
							if (!tutorialAllyAcquired) {

								int tutorialSpawned = 0;

								for (int allySpawnIndex = 0;
									allySpawnIndex < kMaxStageEnemies &&
									tutorialSpawned < kSquareAllyCount;
									allySpawnIndex++) {

									if (stageEnemies[allySpawnIndex].isExist &&
										!stageEnemies[allySpawnIndex].isAlly) {

										stageEnemies[allySpawnIndex].x = tutorialSquareCenterX;
										stageEnemies[allySpawnIndex].y = tutorialSquareCenterY;
										stageEnemies[allySpawnIndex].velocityX = 0.0f;
										stageEnemies[allySpawnIndex].velocityY = 0.0f;
										stageEnemies[allySpawnIndex].wanderTimer = 0;
										stageEnemies[allySpawnIndex].flash = 30;
										stageEnemies[allySpawnIndex].shootTimer = 0;
										stageEnemies[allySpawnIndex].isAlly = 1;
										stageEnemies[allySpawnIndex].isExist = 1;
										stageEnemies[allySpawnIndex].isSummonedAlly = 0;

										tutorialSpawned++;
									}
								}

								tutorialAllyAcquired = 1;
							}


							// 次の練習へ（仲間の獲得と同時に弾切り替えへ進む）
							tutorialStep = 2;

						}
						else {
							// 四角形になっていなければやり直し
							tutorialDashCount = 0;
							lineCount = 0;
						}
					}
				}

			}

			// 画面外に出ないようにする
			if (stagePlayerX < playerRadius) stagePlayerX = playerRadius;
			if (stagePlayerX > 1920.0f - playerRadius) stagePlayerX = 1920.0f - playerRadius;
			if (stagePlayerY < playerRadius) stagePlayerY = playerRadius;
			if (stagePlayerY > 1180.0f - playerRadius) stagePlayerY = 1180.0f - playerRadius;

			// 獲得した仲間をプレイヤーの後ろについてこさせる
			if (tutorialAllyAcquired) {

				// プレイヤーが向いている方向の反対を「後ろ」にする
				behindDirX = -cosf(playerAngle);
				behindDirY = -sinf(playerAngle);
				followTimer++;

				int tutorialAllyTotal = 0;
				for (int allyCountIndex = 0; allyCountIndex < kMaxStageEnemies; allyCountIndex++) {
					if (stageEnemies[allyCountIndex].isExist && stageEnemies[allyCountIndex].isAlly) {
						tutorialAllyTotal++;
					}
				}

				int tutorialAllyIndex = 0;
				for (int allyUpdateIndex = 0; allyUpdateIndex < kMaxStageEnemies; allyUpdateIndex++) {
					if (!stageEnemies[allyUpdateIndex].isExist || !stageEnemies[allyUpdateIndex].isAlly) {
						continue;
					}

					float allySlotX = 0.0f;
					float allySlotY = 0.0f;
					getAllySlot(tutorialAllyIndex, tutorialAllyTotal, stagePlayerX, stagePlayerY, allySlotX, allySlotY);

					float allyFollowX = (allySlotX - stageEnemies[allyUpdateIndex].x) * 0.12f;
					float allyFollowY = (allySlotY - stageEnemies[allyUpdateIndex].y) * 0.12f;
					float allyFollowLength = sqrtf(allyFollowX * allyFollowX + allyFollowY * allyFollowY);

					if (allyFollowLength > 16.0f) {
						allyFollowX = allyFollowX / allyFollowLength * 16.0f;
						allyFollowY = allyFollowY / allyFollowLength * 16.0f;
					}

					stageEnemies[allyUpdateIndex].x += allyFollowX;
					stageEnemies[allyUpdateIndex].y += allyFollowY;
					tutorialAllyIndex++;
				}
			}

			// ==============================
			// 4方向すべて移動したか
			// ==============================

			int tutorialMoveComplete =
				tutorialMoveUp &&
				tutorialMoveDown &&
				tutorialMoveLeft &&
				tutorialMoveRight;

			// 上下左右をすべて移動したらダッシュ練習へ
			if (tutorialMoveComplete && tutorialStep == 0) {
				tutorialStep = 1;
			}

			if (tutorialStep == 1) {
				dashControllerTimer++;

				if (dashControllerTimer >= 5) {
					dashControllerTimer = 0;
					dashControllerFrame++;

					if (dashControllerFrame >= 4) {
						dashControllerFrame = 0;
					}
				}
			}
			else {
				dashControllerFrame = 0;
				dashControllerTimer = 0;
			}

			// ==============================
// チュートリアルの砲台を開く
// ==============================

			if (tutorialStep >= 2) {

				for (int i = 0; i < boxCount; i++) {

					// 発射までの待ち時間を減らす
					if (boxes[i].delay > 0) {
						boxes[i].delay--;
					}

					// 待ち時間が終わったら砲台を開く
					else if (diamonds[i].openSize < 20.0f) {
						diamonds[i].openSize += 2.0f;

						if (diamonds[i].openSize > 20.0f) {
							diamonds[i].openSize = 20.0f;
						}
					}
				}
			}

			// ==============================
// チュートリアルの弾を発射
// ==============================

			if (tutorialStep >= 3 && tutorialShotIndex < boxCount) {

				// 発射間隔を管理
				if (tutorialAttackTimer > 0) {
					tutorialAttackTimer--;
				}

				// 発射間隔が終わったら弾を発射
				if (tutorialAttackTimer <= 0 &&
					diamonds[tutorialShotIndex].openSize >= 20.0f) {

					// 発射方向
					float directionX = cosf(diamonds[tutorialShotIndex].angle);
					float directionY = sinf(diamonds[tutorialShotIndex].angle);

					// 弾の初期位置
					beams[tutorialShotIndex].x = diamonds[tutorialShotIndex].x;
					beams[tutorialShotIndex].y = diamonds[tutorialShotIndex].y;

					// 弾の移動方向
					beams[tutorialShotIndex].velocityX = directionX;
					beams[tutorialShotIndex].velocityY = directionY;

					// 弾の速度
					beams[tutorialShotIndex].speed = 0.5f;

					// 発射状態にする
					beams[tutorialShotIndex].isShot = 1;

					// 軌跡の初期位置
					for (int i = 0; i < 8; i++) {
						beams[tutorialShotIndex].trailX[i] = beams[tutorialShotIndex].x;
						beams[tutorialShotIndex].trailY[i] = beams[tutorialShotIndex].y;
					}

					// 次の砲台へ
					tutorialShotIndex++;

					// 次の弾まで少し待つ
					tutorialAttackTimer = 6;
				}
			}

			// ==============================
// チュートリアルの弾を移動
// ==============================

			for (int i = 0; i < kMaxBoxes; i++) {

				if (beams[i].isShot) {

					// 軌跡を後ろにずらす
					for (int j = 7; j > 0; j--) {
						beams[i].trailX[j] = beams[i].trailX[j - 1];
						beams[i].trailY[j] = beams[i].trailY[j - 1];
					}

					// 最新の位置を記録
					beams[i].trailX[0] = beams[i].x;
					beams[i].trailY[0] = beams[i].y;

					// 徐々に加速
					beams[i].speed += 0.1f + beams[i].speed * 0.2f;

					if (beams[i].speed > 35.0f) {
						beams[i].speed = 35.0f;
					}

					// 向いている方向へ移動
					beams[i].x += beams[i].velocityX * beams[i].speed;
					beams[i].y += beams[i].velocityY * beams[i].speed;

					// 画面外に出たら弾を消す
					if (beams[i].x < -50.0f ||
						beams[i].x > 1970.0f ||
						beams[i].y < -50.0f ||
						beams[i].y > 1230.0f) {

						beams[i].isShot = 0;
					}
				}
			}

			// ==============================
// チュートリアル完了判定
// ==============================

			if (tutorialStep == 3 && tutorialShotIndex >= boxCount) {

				int allBulletsFinished = 1;

				for (int i = 0; i < kMaxBoxes; i++) {
					if (beams[i].isShot) {
						allBulletsFinished = 0;
						break;
					}
				}

				if (allBulletsFinished) {
					tutorialStep = 4;
				}
			}

			// ==============================
// チュートリアル終了後、ボス第1形態へ
// ==============================

			if (tutorialStep == 4) {

				// スペースキー または コントローラーAボタン
				if ((keys[DIK_SPACE] && !preKeys[DIK_SPACE]) ||
					Controller::IsPressed(kPadButton10)) {

					// チュートリアルで獲得した仲間を消す
					for (int tutorialAllyClearIndex = 0;
						tutorialAllyClearIndex < kMaxStageEnemies;
						tutorialAllyClearIndex++) {
						if (stageEnemies[tutorialAllyClearIndex].isExist &&
							stageEnemies[tutorialAllyClearIndex].isAlly) {
							stageEnemies[tutorialAllyClearIndex].isExist = 0;
							stageEnemies[tutorialAllyClearIndex].isAlly = 0;
						}
					}

					// ボス戦の開始時は弾スタートにする
					attackType = 1;

					// ボス第1形態へ移行
					skipToBossPhase(1);
				}
			}

			// ==============================
// コントローラーのアニメーション
// ==============================

// タイマーを進める
			controllerAnimationTimer++;

			// 8フレームごとに次のコマへ
			controllerAnimationFrame = (controllerAnimationTimer / 8) % 4;

			// 背景
			drawBackground();


			// ダッシュの軌道線を描画
			for (int i = 0; i < lineCount; i++) {

				if (lines[i].isExist) {

					Novice::DrawLine(
						(int)lines[i].startX,
						(int)lines[i].startY,
						(int)lines[i].endX,
						(int)lines[i].endY,
						0x66CCFFFF
					);
				}
			}


			// ひし形砲台の描画
			for (int diamondDrawIndex = 0;
				diamondDrawIndex < kMaxBoxes;
				diamondDrawIndex++) {

				if (diamonds[diamondDrawIndex].isExist &&
					boxes[diamondDrawIndex].isExist) {

					float x = diamonds[diamondDrawIndex].x;
					float y = diamonds[diamondDrawIndex].y;
					float angle = diamonds[diamondDrawIndex].angle;
					float open = diamonds[diamondDrawIndex].openSize;

					float frontX = cosf(angle);
					float frontY = sinf(angle);

					float sideX = -sinf(angle);
					float sideY = cosf(angle);

					float size = 20.0f;

					int tipX = (int)(x + frontX * size);
					int tipY = (int)(y + frontY * size);

					int topX = (int)(x + sideX * (size - open));
					int topY = (int)(y + sideY * (size - open));

					int bottomX = (int)(x - sideX * (size - open));
					int bottomY = (int)(y - sideY * (size - open));

					int backX = (int)(x - frontX * size);
					int backY = (int)(y - frontY * size);

					Novice::DrawTriangle(
						tipX, tipY,
						topX, topY,
						backX, backY,
						boxes[diamondDrawIndex].color,
						kFillModeSolid
					);

					Novice::DrawTriangle(
						tipX, tipY,
						backX, backY,
						bottomX, bottomY,
						boxes[diamondDrawIndex].color,
						kFillModeSolid
					);
				}
			}


			// 弾切り替え用コントローラーアニメーション
			if (tutorialStep == 2) {

				switchControllerTimer++;

				// 8フレームごとに次のコマへ
				switchControllerFrame = (switchControllerTimer / 8) % 4;

			}
			else {

				switchControllerTimer = 0;
				switchControllerFrame = 0;
			}

			// 召喚の魔法陣の描画
			drawMagicCircles();

			// ==============================
// チュートリアルの弾を描画
// ==============================

			for (int i = 0; i < kMaxBoxes; i++) {

				if (beams[i].isShot) {

					// 弾の軌跡
					for (int j = 7; j >= 0; j--) {

						int size = 3 + (7 - j);

						float blurScale = (size * 2.0f) / 700.0f;

						// 軌跡のぼかし
						Novice::DrawSprite(
							(int)(beams[i].trailX[j] - size),
							(int)(beams[i].trailY[j] - size),
							bokasiTexture,
							blurScale,
							blurScale,
							0.0f,
							0x33FFFFFF
						);

						// 軌跡の本体
						Novice::DrawEllipse(
							(int)beams[i].trailX[j],
							(int)beams[i].trailY[j],
							size,
							size,
							0.0f,
							0x00FFFFFF,
							kFillModeSolid
						);
					}

					// 弾のぼかし
					Novice::DrawSprite(
						(int)(beams[i].x - 21.0f),
						(int)(beams[i].y - 21.0f),
						bokasiTexture,
						0.06f,
						0.06f,
						0.0f,
						0x33FFFFFF
					);

					// 弾の外側
					Novice::DrawEllipse(
						(int)beams[i].x,
						(int)beams[i].y,
						12,
						12,
						0.0f,
						0x00FFFFFF,
						kFillModeSolid
					);

					// 弾の中心
					Novice::DrawEllipse(
						(int)beams[i].x,
						(int)beams[i].y,
						6,
						6,
						0.0f,
						WHITE,
						kFillModeSolid
					);
				}
			}

			for (int i = 0; i < kMaxPlayerAfterImages; i++) {
				if (!afterImages[i].isExist) continue;

				float ratio = (float)afterImages[i].life / (float)kAfterImageLife;
				if (ratio < 0.0f) ratio = 0.0f;
				if (ratio > 1.0f) ratio = 1.0f;
				unsigned int alpha = (unsigned int)(ratio * 100.0f);

				// 外側のぼかし
				Novice::DrawSprite((int)(afterImages[i].x - 63), (int)(afterImages[i].y - 63),
					bokasiTexture, 0.18f, 0.18f, 0.0f, (alpha / 2) << 24 | 0x000033FF);
				// 内側のぼかし
				Novice::DrawSprite((int)(afterImages[i].x - 45), (int)(afterImages[i].y - 45),
					bokasiTexture, 0.13f, 0.13f, 0.0f, alpha << 24 | 0x000066FF);
				// 星の残像本体
				Novice::DrawSprite((int)(afterImages[i].x - 32), (int)(afterImages[i].y - 32),
					hosiTexture, 1.0f, 1.0f, 0.0f, alpha << 24 | 0x00FFFFFF);
			}

			// プレイヤーのぼかし
			Novice::DrawSprite(
				(int)(stagePlayerX - 52),
				(int)(stagePlayerY - 50),
				bokasiTexture,
				0.15f,
				0.15f,
				0.0f,
				0x330033FF
			);

			// 仲間をプレイヤーより後ろに描画する
			for (int allyDrawIndex = 0; allyDrawIndex < kMaxStageEnemies; allyDrawIndex++) {
				if (stageEnemies[allyDrawIndex].isExist && stageEnemies[allyDrawIndex].isAlly) {
					Novice::DrawSprite(
						(int)(stageEnemies[allyDrawIndex].x - 32),
						(int)(stageEnemies[allyDrawIndex].y - 32),
						allyTexture,
						1.0f, 1.0f, 0.0f, WHITE
					);
				}
			}

			// プレイヤー本体
			Novice::DrawSprite(
				(int)(stagePlayerX - 32),
				(int)(stagePlayerY - 32),
				hosiTexture,
				1.0f,
				1.0f,
				0.0f,
				WHITE
			);


			// ダッシュチュートリアル
			if (tutorialStep == 1) {

				Novice::DrawSpriteRect(
					700,
					300,
					dashControllerFrame * 200,
					0,
					200,
					200,
					controllerTexture2,
					0.5f,
					2.0f,
					0.0f,
					WHITE
				);

			}
			// 弾切り替えチュートリアル
			else if (tutorialStep == 2) {

				Novice::DrawSpriteRect(
					700,
					300,
					switchControllerFrame * 200,
					0,
					200,
					200,
					controllerTexture1,
					0.5f,
					2.0f,
					0.0f,
					WHITE
				);

			}
			// 通常の移動チュートリアル
			else {

				Novice::DrawSpriteRect(
					700,
					300,
					controllerAnimationFrame * 200,
					0,
					200,
					200,
					controllerTexture,
					0.5f,
					2.0f,
					0.0f,
					WHITE
				);
			}


			// チュートリアルの説明画像
			if (tutorialStep == 0) {

				Novice::DrawSprite(
					760, 100,
					moji1,
					2.0f, 2.0f,
					0.0f, WHITE
				);

			}
			else if (tutorialStep == 1) {

				Novice::DrawSprite(
					600, 100,
					moji2,
					2.0f, 2.0f,
					0.0f, WHITE
				);
				Novice::DrawSprite(
					900, 100,
					moji22,
					2.0f, 2.0f,
					0.0f, WHITE
				);

			}
			else if (tutorialStep == 2) {

				Novice::DrawSprite(
					760, 100,
					moji3,  // 弾切り替え用の画像
					2.0f, 2.0f,
					0.0f, WHITE
				);

			}
			else if (tutorialStep == 3) {

				Novice::DrawSprite(
					760, 100,
					moji4,
					2.0f, 2.0f,
					0.0f, WHITE
				);

			}
			else if (tutorialStep == 4) {

				Novice::DrawSprite(
					760, 100,
					moji4,
					2.0f, 2.0f,
					0.0f, WHITE
				);
			}



			// フレーム終了
			Novice::EndFrame();

			// ESCキーで終了
			if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
				break;
			}

			continue;
		}

		// ==============================
		// ステージ（ボス戦前）の処理
		// ==============================
		if (scene == kSceneStage) {

			// --- 更新処理 ---

			// 入力方向
			float stageMoveX = Controller::GetLeftStickX();
			float stageMoveY = Controller::GetLeftStickY();

			if (Controller::IsDown(kPadButton0)) stageMoveY -= 1.0f;
			if (Controller::IsDown(kPadButton1)) stageMoveY += 1.0f;
			if (Controller::IsDown(kPadButton2)) stageMoveX -= 1.0f;
			if (Controller::IsDown(kPadButton3)) stageMoveX += 1.0f;

			if (keys[DIK_W]) stageMoveY -= 1.0f;
			if (keys[DIK_S]) stageMoveY += 1.0f;
			if (keys[DIK_A]) stageMoveX -= 1.0f;
			if (keys[DIK_D]) stageMoveX += 1.0f;

			// プレイヤーの移動
			float stageMoveLength = sqrtf(stageMoveX * stageMoveX + stageMoveY * stageMoveY);

			if (stageMoveLength > 0.0f) {
				stagePlayerX += (stageMoveX / stageMoveLength) * kStageSpeed;
				stagePlayerY += (stageMoveY / stageMoveLength) * kStageSpeed;
			}

			// 画面外に出ないようにする
			if (stagePlayerX < playerRadius) stagePlayerX = playerRadius;
			if (stagePlayerX > 1920.0f - playerRadius) stagePlayerX = 1920.0f - playerRadius;
			if (stagePlayerY < playerRadius) stagePlayerY = playerRadius;
			if (stagePlayerY > 1180.0f - playerRadius) stagePlayerY = 1180.0f - playerRadius;

			// プレイヤーの「後ろ」の向きを更新する
			updateBehindDir(stagePlayerX, stagePlayerY);

			// 呼びかけのクールダウン
			if (callCooldown > 0) {
				callCooldown--;
			}

			// エイムの向きを更新（動いている間は進行方向を向く）
			if (stageMoveLength > 0.0f) {
				aimDirX = stageMoveX / stageMoveLength;
				aimDirY = stageMoveY / stageMoveLength;
			}

			// 仲間（紫の爆弾も含む）は必ずプレイヤーが向いている方向の逆（後ろ）に行く
			behindDirX = -aimDirX;
			behindDirY = -aimDirY;

			// エイム線の先端（画面の中に収める）
			aimEndX = stagePlayerX + aimDirX * kAimLength;
			aimEndY = stagePlayerY + aimDirY * kAimLength;

			if (aimEndX < 0.0f) aimEndX = 0.0f;
			if (aimEndX > 1920.0f) aimEndX = 1920.0f;
			if (aimEndY < 0.0f) aimEndY = 0.0f;
			if (aimEndY > 1180.0f) aimEndY = 1180.0f;

			// 呼びかけ（SPACEキーを長押しでエイム、離したら呼びかけ）
			// 1フレーム前の状態を覚えておく
			preAiming = isAiming;
			// SPACEかボタンを押してる間はエイム中
			isAiming = (keys[DIK_SPACE] || Controller::IsDown(kPadButton10)) ? 1 : 0;

			// 離した瞬間にプレイヤーを中心に呼びかけ
			if (preAiming && !isAiming &&
				callTimer == 0 && callCooldown == 0) {

				callTimer = kCallFrames;
				callRadius = kCallStartRadius;
				callCooldown = kCallCooldownMax;
				callCenterX = stagePlayerX;
				callCenterY = stagePlayerY;
			}

			// 呼びかけの波を広げる
			if (callTimer > 0) {
				callTimer--;
				callRadius += kCallSpeed;
				callCenterX = stagePlayerX;   // 波はプレイヤーについてくる
				callCenterY = stagePlayerY;
			}

			// 敵の更新
			int allyIndex = 0;
			allyCount = 0;

			int stageAllyTotal = 0;

			for (int stageAllyCountIndex = 0; stageAllyCountIndex < kMaxStageEnemies; stageAllyCountIndex++) {
				if (stageEnemies[stageAllyCountIndex].isExist && stageEnemies[stageAllyCountIndex].isAlly) {
					stageAllyTotal++;
				}
			}

			for (int stageEnemyUpdateIndex = 0;
				stageEnemyUpdateIndex < kMaxStageEnemies;
				stageEnemyUpdateIndex++) {

				if (!stageEnemies[stageEnemyUpdateIndex].isExist) {
					continue;
				}

				if (stageEnemies[stageEnemyUpdateIndex].flash > 0) {
					stageEnemies[stageEnemyUpdateIndex].flash--;
				}

				// 野生の敵（赤）の処理
				if (!stageEnemies[stageEnemyUpdateIndex].isAlly) {

					// 呼びかけの波に触れたら仲間（青）になる
					if (callTimer > 0) {

						float callDx = stageEnemies[stageEnemyUpdateIndex].x - callCenterX;
						float callDy = stageEnemies[stageEnemyUpdateIndex].y - callCenterY;

						if (callDx * callDx + callDy * callDy <= callRadius * callRadius) {
							stageEnemies[stageEnemyUpdateIndex].isAlly = 1;
							stageEnemies[stageEnemyUpdateIndex].flash = 12;
						}
					}

					// ふらふら歩き回る
					stageEnemies[stageEnemyUpdateIndex].wanderTimer--;

					if (stageEnemies[stageEnemyUpdateIndex].wanderTimer <= 0) {

						stageEnemies[stageEnemyUpdateIndex].wanderTimer = 60 + rand() % 90;

						if (rand() % 3 == 0) {
							stageEnemies[stageEnemyUpdateIndex].velocityX = 0.0f;
							stageEnemies[stageEnemyUpdateIndex].velocityY = 0.0f;
						}
						else {
							float wanderAngle = (float)(rand() % 628) / 100.0f;
							float wanderSpeed = 0.8f + (float)(rand() % 15) / 10.0f;

							stageEnemies[stageEnemyUpdateIndex].velocityX = cosf(wanderAngle) * wanderSpeed;
							stageEnemies[stageEnemyUpdateIndex].velocityY = sinf(wanderAngle) * wanderSpeed;
						}
					}

					stageEnemies[stageEnemyUpdateIndex].x += stageEnemies[stageEnemyUpdateIndex].velocityX;
					stageEnemies[stageEnemyUpdateIndex].y += stageEnemies[stageEnemyUpdateIndex].velocityY;

					// 歩ける範囲から出たら跳ね返る
					if (stageEnemies[stageEnemyUpdateIndex].x < 30.0f ||
						stageEnemies[stageEnemyUpdateIndex].x > 1890.0f) {
						stageEnemies[stageEnemyUpdateIndex].velocityX *= -1.0f;
					}

					if (stageEnemies[stageEnemyUpdateIndex].y < 330.0f ||
						stageEnemies[stageEnemyUpdateIndex].y > 1150.0f) {
						stageEnemies[stageEnemyUpdateIndex].velocityY *= -1.0f;
					}

					if (stageEnemies[stageEnemyUpdateIndex].x < 30.0f) stageEnemies[stageEnemyUpdateIndex].x = 30.0f;
					if (stageEnemies[stageEnemyUpdateIndex].x > 1890.0f) stageEnemies[stageEnemyUpdateIndex].x = 1890.0f;
					if (stageEnemies[stageEnemyUpdateIndex].y < 330.0f) stageEnemies[stageEnemyUpdateIndex].y = 330.0f;
					if (stageEnemies[stageEnemyUpdateIndex].y > 1150.0f) stageEnemies[stageEnemyUpdateIndex].y = 1150.0f;
				}
				// 仲間（青）の処理
				else {

					// プレイヤーの後ろの群れの中の定位置を決める
					float slotX = 0.0f;
					float slotY = 0.0f;
					getAllySlot(allyIndex, stageAllyTotal, stagePlayerX, stagePlayerY, slotX, slotY);

					// 定位置に向かってついていく
					float followRate = getAllyFollowRate(allyIndex);
					float followX = (slotX - stageEnemies[stageEnemyUpdateIndex].x) * followRate;
					float followY = (slotY - stageEnemies[stageEnemyUpdateIndex].y) * followRate;

					float followLength = sqrtf(followX * followX + followY * followY);

					if (followLength > 16.0f) {
						followX = followX / followLength * 16.0f;
						followY = followY / followLength * 16.0f;
					}

					stageEnemies[stageEnemyUpdateIndex].x += followX;
					stageEnemies[stageEnemyUpdateIndex].y += followY;

					allyIndex++;
					allyCount++;
				}
			}

			// 集めちゃダメな敵（紫）の更新
			// 集めちゃった紫の数
			int badCollectedTotal = 0;

			for (int badCountIndex = 0; badCountIndex < kMaxBadEnemies; badCountIndex++) {
				if (badEnemies[badCountIndex].isExist && badEnemies[badCountIndex].isCollected) {
					badCollectedTotal++;
				}
			}

			int badCollectedIndex = 0;

			// 紫の敵を1体ずつ更新
			for (int badUpdateIndex = 0; badUpdateIndex < kMaxBadEnemies; badUpdateIndex++) {

				if (!badEnemies[badUpdateIndex].isExist) {
					continue;
				}

				// 集めてしまった紫の敵：群れについていき、2秒後に爆発する
				if (badEnemies[badUpdateIndex].isCollected) {

					// 群れの外側の定位置についていく
					float badSlotX = 0.0f;
					float badSlotY = 0.0f;
					getAllySlot(stageAllyTotal + badCollectedIndex, stageAllyTotal + badCollectedTotal, stagePlayerX, stagePlayerY, badSlotX, badSlotY);

					// 紫は少し速めに追いかける
					float badFollowX = (badSlotX - badEnemies[badUpdateIndex].x) * 0.12f;
					float badFollowY = (badSlotY - badEnemies[badUpdateIndex].y) * 0.12f;
					float badFollowLength = sqrtf(badFollowX * badFollowX + badFollowY * badFollowY);

					// 速さに上限をつける
					if (badFollowLength > 16.0f) {
						badFollowX = badFollowX / badFollowLength * 16.0f;
						badFollowY = badFollowY / badFollowLength * 16.0f;
					}

					// 動かす
					badEnemies[badUpdateIndex].x += badFollowX;
					badEnemies[badUpdateIndex].y += badFollowY;

					badCollectedIndex++;

					// 爆発までのカウントダウン
					badEnemies[badUpdateIndex].bombTimer--;

					// 時間になったら爆発して、周りの仲間を巻き込む
					if (badEnemies[badUpdateIndex].bombTimer <= 0) {

						float blastX = badEnemies[badUpdateIndex].x;
						float blastY = badEnemies[badUpdateIndex].y;

						badEnemies[badUpdateIndex].isExist = 0;
						spawnSmallExplosion(blastX, blastY, kBadBlastScale);

						// 範囲内の仲間を消す
						for (int victimIndex = 0; victimIndex < kMaxStageEnemies; victimIndex++) {

							if (!stageEnemies[victimIndex].isExist || !stageEnemies[victimIndex].isAlly) {
								continue;
							}

							float victimDx = stageEnemies[victimIndex].x - blastX;
							float victimDy = stageEnemies[victimIndex].y - blastY;

							if (victimDx * victimDx + victimDy * victimDy <= kBadBlastRadius * kBadBlastRadius) {
								stageEnemies[victimIndex].isExist = 0;
								// 爆発の絵は本体の1個だけにするため、巻き込まれた仲間の爆発エフェクトは出さない
								(void)kBadVictimScale; // 未使用警告を避けるため（巻き込まれた仲間の爆発を出さなくなったので）
							}
						}

						// 範囲内にいる他の紫の敵も誘爆させる
						for (int chainIndex = 0; chainIndex < kMaxBadEnemies; chainIndex++) {

							if (!badEnemies[chainIndex].isExist || !badEnemies[chainIndex].isCollected) {
								continue;
							}

							float chainDx = badEnemies[chainIndex].x - blastX;
							float chainDy = badEnemies[chainIndex].y - blastY;

							if (chainDx * chainDx + chainDy * chainDy <= kBadBlastRadius * kBadBlastRadius &&
								badEnemies[chainIndex].bombTimer > 6) {
								badEnemies[chainIndex].bombTimer = 6;
							}
						}
					}

					continue;
				}

				// 呼びかけの波に触れたら集めてしまう（2秒後に爆発）
				if (callTimer > 0) {

					float badCallDx = badEnemies[badUpdateIndex].x - callCenterX;
					float badCallDy = badEnemies[badUpdateIndex].y - callCenterY;

					if (badCallDx * badCallDx + badCallDy * badCallDy <= callRadius * callRadius) {

						badEnemies[badUpdateIndex].isCollected = 1;
						badEnemies[badUpdateIndex].bombTimer = kBadBombFrames;
						continue;
					}
				}

				// ふらふら歩き回る
				badEnemies[badUpdateIndex].wanderTimer--;

				if (badEnemies[badUpdateIndex].wanderTimer <= 0) {

					badEnemies[badUpdateIndex].wanderTimer = 60 + rand() % 90;

					if (rand() % 3 == 0) {
						badEnemies[badUpdateIndex].velocityX = 0.0f;
						badEnemies[badUpdateIndex].velocityY = 0.0f;
					}
					else {
						float badWanderAngle = (float)(rand() % 628) / 100.0f;
						float badWanderSpeed = 0.8f + (float)(rand() % 15) / 10.0f;

						badEnemies[badUpdateIndex].velocityX = cosf(badWanderAngle) * badWanderSpeed;
						badEnemies[badUpdateIndex].velocityY = sinf(badWanderAngle) * badWanderSpeed;
					}
				}

				// 動かす
				badEnemies[badUpdateIndex].x += badEnemies[badUpdateIndex].velocityX;
				badEnemies[badUpdateIndex].y += badEnemies[badUpdateIndex].velocityY;

				// 歩ける範囲から出たら跳ね返る
				if (badEnemies[badUpdateIndex].x < 30.0f || badEnemies[badUpdateIndex].x > 1890.0f) {
					badEnemies[badUpdateIndex].velocityX *= -1.0f;
				}

				if (badEnemies[badUpdateIndex].y < 330.0f || badEnemies[badUpdateIndex].y > 1150.0f) {
					badEnemies[badUpdateIndex].velocityY *= -1.0f;
				}

				// 念のため範囲内に戻す
				if (badEnemies[badUpdateIndex].x < 30.0f) badEnemies[badUpdateIndex].x = 30.0f;
				if (badEnemies[badUpdateIndex].x > 1890.0f) badEnemies[badUpdateIndex].x = 1890.0f;
				if (badEnemies[badUpdateIndex].y < 330.0f) badEnemies[badUpdateIndex].y = 330.0f;
				if (badEnemies[badUpdateIndex].y > 1150.0f) badEnemies[badUpdateIndex].y = 1150.0f;
			}

			// 小さな爆発エフェクトの更新
			for (int smallExplosionUpdateIndex = 0; smallExplosionUpdateIndex < kMaxSmallExplosions; smallExplosionUpdateIndex++) {

				if (smallExplosions[smallExplosionUpdateIndex].isExist) {

					smallExplosions[smallExplosionUpdateIndex].life--;

					if (smallExplosions[smallExplosionUpdateIndex].life <= 0) {
						smallExplosions[smallExplosionUpdateIndex].isExist = 0;
					}
				}
			}

			// 扉に入ったらボス戦へ
			if (stagePlayerX > kDoorX - kDoorWidth / 2.0f &&
				stagePlayerX < kDoorX + kDoorWidth / 2.0f &&
				stagePlayerY > kDoorY - kDoorHeight / 2.0f &&
				stagePlayerY < kDoorY + kDoorHeight / 2.0f) {

				scene = kSceneBoss;

				// ボス戦BGMを再生（ループあり・音量50%）
				bossBgmVoice = Novice::PlayAudio(bossBgm, 1, 0.5f);

				// 仲間をボス戦のプレイヤーの後ろに並べる
				resetFollow(playerX, playerY);
				int bossAllyIndex = 0;
				int bossAllyTotal = 0;

				for (int bossAllyCountIndex = 0; bossAllyCountIndex < kMaxStageEnemies; bossAllyCountIndex++) {
					if (stageEnemies[bossAllyCountIndex].isExist && stageEnemies[bossAllyCountIndex].isAlly) {
						bossAllyTotal++;
					}
				}

				for (int bossAllySetIndex = 0; bossAllySetIndex < kMaxStageEnemies; bossAllySetIndex++) {

					if (stageEnemies[bossAllySetIndex].isExist && stageEnemies[bossAllySetIndex].isAlly) {

						float bossSlotX = 0.0f;
						float bossSlotY = 0.0f;
						getAllySlot(bossAllyIndex, bossAllyTotal, playerX, playerY, bossSlotX, bossSlotY);

						stageEnemies[bossAllySetIndex].x = bossSlotX;
						stageEnemies[bossAllySetIndex].y = bossSlotY;
						stageEnemies[bossAllySetIndex].shootTimer = 20 + rand() % 60;

						bossAllyIndex++;
					}
				}
			}

			// --- 描画処理 ---

			// 地面
			Novice::DrawBox(0, 0, 1920, 1180, 0, 0x14201AFF, kFillModeSolid);

			// 扉の光（プレイヤーが近づくと明るくなる）
			float doorDx = stagePlayerX - kDoorX;
			float doorDy = stagePlayerY - kDoorY;
			unsigned int doorInnerColor = 0x1A0F05FF;

			if (doorDx * doorDx + doorDy * doorDy < 350.0f * 350.0f) {
				doorInnerColor = 0xFFD27AFF;
			}

			// 扉の枠
			Novice::DrawBox(
				(int)(kDoorX - kDoorWidth / 2.0f - 14.0f),
				(int)(kDoorY - kDoorHeight / 2.0f - 14.0f),
				(int)(kDoorWidth + 28.0f),
				(int)(kDoorHeight + 14.0f),
				0.0f,
				0x8B5A2BFF,
				kFillModeSolid
			);

			// 扉の内側
			Novice::DrawBox(
				(int)(kDoorX - kDoorWidth / 2.0f),
				(int)(kDoorY - kDoorHeight / 2.0f),
				(int)kDoorWidth,
				(int)kDoorHeight,
				0.0f,
				doorInnerColor,
				kFillModeSolid
			);

			// 扉のドアノブ
			Novice::DrawEllipse(
				(int)(kDoorX + kDoorWidth / 2.0f - 22.0f),
				(int)kDoorY,
				7,
				7,
				0.0f,
				0xFFD700FF,
				kFillModeSolid
			);

			// エイム線（SPACE長押し中）
			if (isAiming) {

				// プレイヤーから先端までの線
				Novice::DrawLine(
					(int)stagePlayerX,
					(int)stagePlayerY,
					(int)aimEndX,
					(int)aimEndY,
					0x66AAFFFF
				);

				// 呼びかけが届く範囲（プレイヤーを中心にした円）
				Novice::DrawEllipse(
					(int)stagePlayerX,
					(int)stagePlayerY,
					// (int)(kCallStartRadius + kCallSpeed * kCallFrames),
					// (int)(kCallStartRadius + kCallSpeed * kCallFrames),
					(int)(kCallStartRadius + kCallSpeed * (kCallFrames - 1)),
					(int)(kCallStartRadius + kCallSpeed * (kCallFrames - 1)),
					0.0f,
					0x88CCFFFF,
					kFillModeWireFrame
				);

				// 先端の印
				Novice::DrawEllipse(
					(int)aimEndX,
					(int)aimEndY,
					8,
					8,
					0.0f,
					0x66AAFFFF,
					kFillModeSolid
				);
			}

			// 呼びかけの波
			if (callTimer > 0) {

				// en.pngは600x600だが、輪の部分は直径約385px、輪の中心は(301, 297)
				const float kEnCircleSize = 385.0f;
				const float kEnCenterX = 301.0f;
				const float kEnCenterY = 297.0f;
				float callScale = (callRadius * 2.0f) / kEnCircleSize;

				Novice::DrawSprite(
					// (int)(stagePlayerX - callRadius),
					// (int)(stagePlayerY - callRadius),
					(int)(stagePlayerX - kEnCenterX * callScale),
					(int)(stagePlayerY - kEnCenterY * callScale),
					enTexture,
					callScale,
					callScale,
					0.0f,
					0xAADDFFFF
				);


			}

			// 敵の描画（野生＝赤、仲間＝青）
			for (int stageEnemyDrawIndex = 0;
				stageEnemyDrawIndex < kMaxStageEnemies;
				stageEnemyDrawIndex++) {

				if (!stageEnemies[stageEnemyDrawIndex].isExist) {
					continue;
				}

				unsigned int enemyColor = 0xFF2222FF;
				unsigned int enemyRimColor = 0x990000FF;

				if (stageEnemies[stageEnemyDrawIndex].isAlly) {
					enemyColor = 0x3366FFFF;
					enemyRimColor = 0x112299FF;
				}

				// 縁
				Novice::DrawEllipse(
					(int)stageEnemies[stageEnemyDrawIndex].x,
					(int)stageEnemies[stageEnemyDrawIndex].y,
					(int)kStageEnemyRadius + 3,
					(int)kStageEnemyRadius + 3,
					0.0f,
					enemyRimColor,
					kFillModeSolid
				);

				// 本体
				Novice::DrawEllipse(
					(int)stageEnemies[stageEnemyDrawIndex].x,
					(int)stageEnemies[stageEnemyDrawIndex].y,
					(int)kStageEnemyRadius,
					(int)kStageEnemyRadius,
					0.0f,
					enemyColor,
					kFillModeSolid
				);

				// 仲間になった瞬間の光
				if (stageEnemies[stageEnemyDrawIndex].flash > 0) {
					Novice::DrawEllipse(
						(int)stageEnemies[stageEnemyDrawIndex].x,
						(int)stageEnemies[stageEnemyDrawIndex].y,
						(int)kStageEnemyRadius + 6 + stageEnemies[stageEnemyDrawIndex].flash * 2,
						(int)kStageEnemyRadius + 6 + stageEnemies[stageEnemyDrawIndex].flash * 2,
						0.0f,
						WHITE,
						kFillModeWireFrame
					);
				}
			}

			// 集めちゃダメな敵（紫）の描画
			for (int badDrawIndex = 0; badDrawIndex < kMaxBadEnemies; badDrawIndex++) {

				if (!badEnemies[badDrawIndex].isExist) {
					continue;
				}

				unsigned int badColor = 0xAA33FFFF;
				unsigned int badRimColor = 0x550099FF;

				// 集めてしまった敵は、爆発が近づくほど速く点滅する
				if (badEnemies[badDrawIndex].isCollected) {

					int blinkInterval = 12;
					if (badEnemies[badDrawIndex].bombTimer <= 60) blinkInterval = 6;
					if (badEnemies[badDrawIndex].bombTimer <= 30) blinkInterval = 3;

					if ((badEnemies[badDrawIndex].bombTimer / blinkInterval) % 2 == 0) {
						badColor = WHITE;
					}

					// 巻き込まれる範囲
					Novice::DrawEllipse(
						(int)badEnemies[badDrawIndex].x,
						(int)badEnemies[badDrawIndex].y,
						(int)kBadBlastRadius,
						(int)kBadBlastRadius,
						0.0f,
						0xAA33FF88,
						kFillModeWireFrame
					);
				}

				// 縁
				Novice::DrawEllipse(
					(int)badEnemies[badDrawIndex].x,
					(int)badEnemies[badDrawIndex].y,
					(int)kStageEnemyRadius + 3,
					(int)kStageEnemyRadius + 3,
					0.0f,
					badRimColor,
					kFillModeSolid
				);

				// 本体
				Novice::DrawEllipse(
					(int)badEnemies[badDrawIndex].x,
					(int)badEnemies[badDrawIndex].y,
					(int)kStageEnemyRadius,
					(int)kStageEnemyRadius,
					0.0f,
					badColor,
					kFillModeSolid
				);
			}

			// 小さな爆発エフェクトの描画（bakuhatu.png）
			for (int smallExplosionDrawIndex = 0; smallExplosionDrawIndex < kMaxSmallExplosions; smallExplosionDrawIndex++) {

				if (!smallExplosions[smallExplosionDrawIndex].isExist) {
					continue;
				}

				// 爆発のアニメーションフレームを計算（9コマ）
				int smallFrame = (kSmallExplosionFrames - smallExplosions[smallExplosionDrawIndex].life) * 9 / kSmallExplosionFrames;
				if (smallFrame < 0) smallFrame = 0;
				if (smallFrame > 8) smallFrame = 8;

				float smallScale = smallExplosions[smallExplosionDrawIndex].scale;
				int smallHalfSize = (int)(62.0f * smallScale);

				// 画像の一部だけ切り出して描く
				Novice::DrawSpriteRect(
					(int)smallExplosions[smallExplosionDrawIndex].x - smallHalfSize,
					(int)smallExplosions[smallExplosionDrawIndex].y - smallHalfSize,
					smallFrame * 124,
					0,
					124,
					124,
					bakuhatuTexture,
					(124.0f / 1116.0f) * smallScale,
					smallScale,
					0.0f,
					WHITE
				);
			}

			// プレイヤーの描画
			Novice::DrawSprite(
				(int)(stagePlayerX - 52),
				(int)(stagePlayerY - 50),
				bokasiTexture,
				0.15f,
				0.15f,
				0.0f,
				0x330033FF
			);

			Novice::DrawSprite(
				(int)(stagePlayerX - 32),
				(int)(stagePlayerY - 32),
				hosiTexture,
				1.0f,
				1.0f,
				0.0f,
				WHITE
			);

			// フレームの終了
			Novice::EndFrame();

			// ESCキーが押されたらループを抜ける
			if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
				break;
			}

			continue;
		}

		///
		/// ↓更新処理ここから
		///

		// シールドブレイク中のタイマー
		if (bossShieldBreakTimer > 0) {
			bossShieldBreakTimer--;
		}

		// バリアが壊れたときの演出タイマー
		if (bossBarrierBreakTimer > 0) {

			if (bossBarrierBreakTimer == 30) {

				screenShakeTimer = 25;
				Controller::SetVibration(60000, 60000);
				vibrationTimer = 8;

				// バリアのふちから、破片が外へ飛び散る
				const int kBarrierShardCount = 28;

				for (int shardSpawnCount = 0; shardSpawnCount < kBarrierShardCount; shardSpawnCount++) {

					for (int shardSpawnIndex = 0; shardSpawnIndex < kMaxBarrierShards; shardSpawnIndex++) {

						if (!barrierShards[shardSpawnIndex].isExist) {

							float shardAngle = 6.2831853f * (float)shardSpawnCount / (float)kBarrierShardCount
								+ (float)(rand() % 100 - 50) / 400.0f;
							float shardSpeed = 5.0f + (float)(rand() % 100) / 10.0f;
							float shardRadius = bossRadius + kBossBarrierExtraRadius;

							barrierShards[shardSpawnIndex].x = bossX + cosf(shardAngle) * shardRadius;
							barrierShards[shardSpawnIndex].y = bossY + sinf(shardAngle) * shardRadius;
							barrierShards[shardSpawnIndex].velocityX = cosf(shardAngle) * shardSpeed;
							barrierShards[shardSpawnIndex].velocityY = sinf(shardAngle) * shardSpeed;
							barrierShards[shardSpawnIndex].angle = (float)(rand() % 628) / 100.0f;
							barrierShards[shardSpawnIndex].spin = (float)(rand() % 100 - 50) / 200.0f;
							barrierShards[shardSpawnIndex].size = 14.0f + (float)(rand() % 14);
							barrierShards[shardSpawnIndex].life = kBarrierShardLife;
							barrierShards[shardSpawnIndex].isExist = 1;
							break;
						}
					}
				}
			}

			bossBarrierBreakTimer--;
		}

		// 弾が当たったときのバリアの表示タイマー
		if (barrierHitTimer > 0) {
			barrierHitTimer--;
		}

		// バリアの破片の更新
		for (int shardUpdateIndex = 0; shardUpdateIndex < kMaxBarrierShards; shardUpdateIndex++) {

			if (!barrierShards[shardUpdateIndex].isExist) {
				continue;
			}

			barrierShards[shardUpdateIndex].x += barrierShards[shardUpdateIndex].velocityX;
			barrierShards[shardUpdateIndex].y += barrierShards[shardUpdateIndex].velocityY;
			barrierShards[shardUpdateIndex].velocityX *= 0.94f;
			barrierShards[shardUpdateIndex].velocityY *= 0.94f;
			barrierShards[shardUpdateIndex].angle += barrierShards[shardUpdateIndex].spin;
			barrierShards[shardUpdateIndex].life--;

			if (barrierShards[shardUpdateIndex].life <= 0) {
				barrierShards[shardUpdateIndex].isExist = 0;
			}
		}

		// シールド破壊エフェクトのタイマー
		if (shieldBreakEffectTimer > 0) {
			shieldBreakEffectTimer--;

			// 第1形態の破壊演出が終わったら、第1・第2形態を交互に表示する
			if (shieldBreakEffectTimer == 0 && bossPhase == 1 && bossShield <= 0) {
				bossPhaseTransitionActive = 1;
				bossShieldBreakTimer = 0;
			}
			// 第2形態の破壊演出が終わったら、第3形態へ進む
			else if (shieldBreakEffectTimer == 0 && bossPhase == 2 && bossShield <= 0) {

				bossPhase = 3;
				bossShieldMax = kBossShieldMax3;
				bossBarrier = kBossBarrierMax;

				// 背景が猛スピードで流れる前に、説明画像を見せる
				setumeiPage = 1;
				setumeiClosing = 0;
				setumeiWait = 20;
				setumeiTimer = 0;

				// 第2形態は画面外へ行って、そのあと第3形態が出てくる（バリアは出てくるときに張る）
				bossBarrier = 0;
				bossIntroStage = 1;
				bossIntroTimer = 0;
				bossExitSpeedY = 0.0f;
				bossBgmFadeTimer = kBossBgmFadeFrames;   // 第2形態の音楽を少しずつ小さくする

				bossShield = bossShieldMax;
				bossShieldBreakTimer = 0;

				// 攻撃を最初からやり直す
				bossState = 0;
				bossAttackTimer = 60;
				bossAfterBigAttack = 0;
				bossChainLeft = 0;
				bossIsCloneCharge = 0;
				bossRotLaserUsed = 1;
				bossIsInvincible = 0;

				float phaseSpeed = 11.0f;
				if (bossSpeedX > 0.0f) {
					bossSpeedX = phaseSpeed;
				}
				else {
					bossSpeedX = -phaseSpeed;
				}

				for (int phaseCloneIndex = 0; phaseCloneIndex < kMaxBossClones; phaseCloneIndex++) {
					bossClones[phaseCloneIndex].isExist = 0;
				}

				screenShakeTimer = 30;
			}
		}

		// 第1形態から第2形態への切り替え演出
		if (bossPhaseTransitionActive) {

			// シールド破壊エフェクトが終わるまでは、点滅を始めずに待つ
			if (shieldBreakEffectTimer <= 0) {
				bossPhaseTransitionTimer++;
				bossPhaseTransitionCounter++;

				if (bossPhaseTransitionCounter >= bossPhaseTransitionInterval) {
					bossPhaseTransitionCounter = 0;
					bossTransitionVisualPhase = (bossTransitionVisualPhase == 1) ? 2 : 1;

					// 切り替わるたびに間隔を短くして、だんだん速くする
					if (bossPhaseTransitionInterval > kBossPhaseTransitionMinInterval) {
						bossPhaseTransitionInterval -= 2;
						if (bossPhaseTransitionInterval < kBossPhaseTransitionMinInterval) {
							bossPhaseTransitionInterval = kBossPhaseTransitionMinInterval;
						}
					}
				}

				if (bossPhaseTransitionTimer >= kBossPhaseTransitionFrames) {
					// 最後は第2形態に固定して、通常の第2形態を開始
					bossPhaseTransitionActive = 0;
					bossPhase = 2;
					bossTransitionVisualPhase = 2;
					bossShieldMax = kBossShieldMax2;
					bossShield = bossShieldMax;
					bossShieldBreakTimer = 0;
					bossState = 0;
					bossAttackTimer = 60;
					bossAfterBigAttack = 0;
					bossChainLeft = 0;
					bossIsCloneCharge = 0;
					bossRotLaserUsed = 1;
					bossIsInvincible = 0;
					bossSpeedX = 9.0f * bossTransitionDirection;

					for (int phaseCloneIndex = 0; phaseCloneIndex < kMaxBossClones; phaseCloneIndex++) {
						bossClones[phaseCloneIndex].isExist = 0;
					}

					screenShakeTimer = 30;
				}
			}
		}

		// 第3形態を倒したあとの演出（スローモーションでパーティクルを出して、最後に大爆発）
		if (bossDeathTimer > 0) {

			bossDeathTimer++;

			// ボスは動かない・攻撃しない・やられない（演出中はプレイヤーも当たらない）
			bossIsInvincible = 1;
			bossState = 0;
			bossChainLeft = 0;
			bossAttackTimer = 9999;

			if (playerInvincibleTimer < 2) {
				playerInvincibleTimer = 2;
			}

			for (int deathCloneIndex = 0; deathCloneIndex < kMaxBossClones; deathCloneIndex++) {
				bossClones[deathCloneIndex].isExist = 0;
			}

			if (bossDeathTimer < kBossDeathSlowFrames) {

				// スローモーション中：ボスが揺れて、まわりから火花と爆発の輪が出る
				if (screenShakeTimer < 3) {
					screenShakeTimer = 3;
				}

				if (bossDeathTimer % 4 == 0) {
					spawnBossDeathParticles(
						bossX + (float)(rand() % 121 - 60),
						bossY + (float)(rand() % 121 - 60),
						6,
						9.0f
					);
				}

				if (bossDeathTimer % 12 == 0) {
					spawnBossDeathRing(
						bossX + (float)(rand() % 161 - 80),
						bossY + (float)(rand() % 161 - 80)
					);
				}
			}
			else if (bossDeathTimer == kBossDeathSlowFrames) {

				// 最後の大爆発：パーティクルを一気に出して、ボスを消す
				spawnBossDeathParticles(bossX, bossY, 160, 24.0f);
				spawnBossDeathRing(bossX, bossY);
				spawnBossDeathRing(bossX - 60.0f, bossY + 30.0f);
				spawnBossDeathRing(bossX + 60.0f, bossY - 30.0f);

				screenShakeTimer = 40;

				bossX = -5000.0f;
				bossY = -5000.0f;
			}

			// 演出が終わったら、ゲームクリアの画面へ
			if (bossDeathTimer >= kBossDeathFrames) {
				skipToStage();   // ボス戦の状態やBGMを元に戻す（シーンはこのあとクリアにする）
				scene = kSceneClear;
				clearTimer = 0;
			}
		}

		// 第2形態を倒したあとの演出（背景が速く流れている間に、第2形態が画面外へ → 第3形態が上から出てくる）
		if (bossIntroStage != 0) {

			bossIsInvincible = 1;
			bossState = 0;
			bossChainLeft = 0;
			bossAttackTimer = 9999;   // 演出中は攻撃しない（待機の絵のまま）
			bossIntroTimer++;

			if (bossIntroStage == 1) {

				// 上へ加速して画面の外へ
				bossExitSpeedY -= 1.4f;
				bossY += bossExitSpeedY;

				if (bossY < -260.0f) {
					bossIntroStage = 2;
					bossIntroTimer = 0;
					bossX = 960.0f;
					bossY = kBossEnterStartY;
					bossBarrier = kBossBarrierMax;
				}
			}
			else {

				// 上から、だんだんゆっくりになりながら下りてくる
				float enterRate = (float)bossIntroTimer / (float)kBossEnterFrames;

				if (enterRate > 1.0f) {
					enterRate = 1.0f;
				}

				float enterEase = 1.0f - (1.0f - enterRate) * (1.0f - enterRate);
				bossY = kBossEnterStartY + (kBossHomeY - kBossEnterStartY) * enterEase;

				if (bossIntroTimer >= kBossEnterFrames) {
					bossIntroStage = 0;
					bossIntroTimer = 0;
					bossY = kBossHomeY;
					bossIsInvincible = 0;
					bossAttackTimer = 60;
					screenShakeTimer = 20;

					// 降りてきた音を鳴らして、第3形態の音楽を流す（ループあり・音量50%）
					Novice::PlayAudio(clearSound, 0, 0.5f);

					if (bossBgm3Voice == -1 || !Novice::IsPlayingAudio(bossBgm3Voice)) {
						bossBgm3Voice = Novice::PlayAudio(bossBgm3, 1, 0.5f);
					}
				}
			}
		}

		// 第2形態の音楽を少しずつ小さくして、最後に止める
		if (bossBgmFadeTimer > 0) {

			bossBgmFadeTimer--;

			if (bossBgmVoice != -1) {

				if (bossBgmFadeTimer <= 0) {
					Novice::StopAudio(bossBgmVoice);
					bossBgmVoice = -1;
				}
				else {
					Novice::SetAudioVolume(bossBgmVoice, 0.5f * (float)bossBgmFadeTimer / (float)kBossBgmFadeFrames);
				}
			}
		}

		// 第1形態の登場演出（何も起きない → ワープが開く → ボスが出てくる → ワープが閉じる。そのあと攻撃が始まる）
		if (bossWarpTimer > 0) {

			bossWarpTimer++;
			bossIsInvincible = 1;
			bossState = 0;
			bossChainLeft = 0;
			bossAttackTimer = 120;

			// ワープが開く瞬間と、ボスが出きった瞬間に画面を揺らす
			if (bossWarpTimer == kBossWarpWaitFrames) {
				screenShakeTimer = 20;
			}

			// ボスが出てき始めたら、音楽を流す
			if (bossWarpTimer == kBossWarpWaitFrames + kBossWarpOpenFrames) {
				if (bossBgmVoice == -1 || !Novice::IsPlayingAudio(bossBgmVoice)) {
					bossBgmVoice = Novice::PlayAudio(bossBgm, 1, 0.5f);
				}
			}

			if (bossWarpTimer == kBossWarpWaitFrames + kBossWarpOpenFrames + kBossWarpEmergeFrames) {
				screenShakeTimer = 15;
			}

			if (bossWarpTimer >= kBossWarpTotalFrames) {
				bossWarpTimer = 0;
				bossIsInvincible = 0;
				bossAttackTimer = 120;
			}
		}

		// 第1形態から第2形態への切り替え中は、ボスを完全に停止させて攻撃させない
		if (bossPhaseTransitionActive) {
			bossIsInvincible = 1;
			bossState = 0;
			bossAttackTimer = 9999;
			bossSpeedX = 0.0f;
			bossChainLeft = 0;
			bossIsCloneCharge = 0;

			for (int transitionBombIndex = 0; transitionBombIndex < kMaxBombs; transitionBombIndex++) {
				bombs[transitionBombIndex].isExist = 0;
			}
			for (int transitionCloneIndex = 0; transitionCloneIndex < kMaxBossClones; transitionCloneIndex++) {
				bossClones[transitionCloneIndex].isExist = 0;
			}
			for (int transitionSummonIndex = 0; transitionSummonIndex < kMaxSummons; transitionSummonIndex++) {
				summons[transitionSummonIndex].isExist = 0;
			}
		}

		// シールドが半分以下になったら、今の攻撃を中断して無敵になり、回転レーザーを使う
		if (!bossRotLaserUsed && bossShield > 0 && bossShield <= bossShieldMax / 2 && bossState != 6) {

			bossRotLaserUsed = 1;
			bossIsInvincible = 1;
			bossState = 6;
			bossRotLaserTimer = 0;
			bossRotLaserHit = 0;
			bossIsCloneCharge = 0;
			bossChainLeft = 0;
			bossRotLaserDir = (rand() % 2 == 0) ? 1.0f : -1.0f;

			// 画面の上のまん中から見て、プレイヤーより少し手前の向きから回り始める
			bossRotLaserAngle = atan2f(playerY - kRotLaserCenterY, playerX - kRotLaserCenterX) - bossRotLaserDir * 1.0f;

			// 突進中の分身は消す
			for (int rotStartCloneIndex = 0; rotStartCloneIndex < kMaxBossClones; rotStartCloneIndex++) {
				bossClones[rotStartCloneIndex].isExist = 0;
			}

			screenShakeTimer = 20;
		}

		// 大技を始める共通の処理（無敵になって、今の攻撃を中断する）
		auto startBigAttack = [&](int nextState) {

			bossBigTimer = 0;
			bossBigHit = 0;
			bossIsInvincible = 1;
			bossState = nextState;
			bossChainLeft = 0;
			bossIsCloneCharge = 0;

			for (int bigCloneIndex = 0; bigCloneIndex < kMaxBossClones; bigCloneIndex++) {
				bossClones[bigCloneIndex].isExist = 0;
			}

			screenShakeTimer = 20;
			};

		// 第2形態：シールドが半分以下で十字レーザー
		// 第3形態：シールドが2/3以下でバリア爆発、1/3以下で全画面ビーム
		if ((bossState < 6 || bossState == 11 || bossState == 12 || bossState == 13 || bossState == 14 || bossState == 15) && bossShield > 0) {

			if (bossPhase == 2 && !bossCrossUsed && bossShield <= bossShieldMax / 2) {

				bossCrossUsed = 1;
				startBigAttack(7);
			}
			else if (bossPhase == 3 && !bossReflectUsed && bossShield <= bossShieldMax / 2) {

				bossReflectUsed = 1;
				startBigAttack(10);
			}
			else if (kPhase3OldBigAttack && bossPhase == 3 && !bossBlastUsed && bossShield <= bossShieldMax * 2 / 3) {

				bossBlastUsed = 1;
				startBigAttack(8);

				// 輪のすき間の向きを決める
				for (int blastInitIndex = 0; blastInitIndex < kBlastRings; blastInitIndex++) {
					blastGapAngle[blastInitIndex] = (float)(rand() % 628) / 100.0f - 3.14f;
					blastRingHit[blastInitIndex] = 0;
				}
			}
			else if (kPhase3OldBigAttack && bossPhase == 3 && !bossBeamUsed && bossShield <= bossShieldMax / 3) {

				bossBeamUsed = 1;
				startBigAttack(9);
				fullBeamSafeSide = rand() % 2;
			}
		}

		// 召喚中とレーザー中は、絵を切り替えるカウントを進める（それ以外は0に戻す）
		if (bossState == 5 || bossState == 6 || bossState == 7 || bossState == 9 || bossState == 10 || bossState == 11 || bossState == 13) {
			bossActionAnimTimer++;
		}
		else {
			bossActionAnimTimer = 0;
		}

		// 第2・第3形態の間はアニメーション
		if (bossPhase == 2 || bossPhase == 3) {

			bossIdleAnimationTimer++;

			if (bossIdleAnimationTimer >= 20) {
				bossIdleAnimationTimer = 0;
				bossIdleAnimationFrame++;

				if (bossIdleAnimationFrame >= 4) {
					bossIdleAnimationFrame = 0;
				}
			}
		}
		else {
			bossIdleAnimationTimer = 0;
			bossIdleAnimationFrame = 0;
		}

		// ボスの移動・突進処理 

		// 突進準備の外にいる間は、準備の長さを覚え直せるようにリセットしておく
		if (bossState != 1) {
			bossChargeWarnMax = 0;
		}

		if (bossWarpTimer > 0) {

			// 登場演出中は、ボスを動かさない・攻撃させない
		}

		else if (bossState == 0) {

			// シールドが半分以下になったら、回転レーザーを使う
			if (!bossRotLaserUsed && bossShield > 0 && bossShield <= bossShieldMax / 2) {

				bossRotLaserUsed = 1;
				bossState = 6;
				bossRotLaserTimer = 0;
				bossRotLaserHit = 0;
				bossRotLaserDir = (rand() % 2 == 0) ? 1.0f : -1.0f;

				// 画面の上のまん中から見て、プレイヤーより少し手前の向きから回り始める
				bossRotLaserAngle = atan2f(playerY - kRotLaserCenterY, playerX - kRotLaserCenterX) - bossRotLaserDir * 1.0f;

				screenShakeTimer = 20;
			}

			// ふわふわ動くためのカウント
			ufoMoveTimer++;

			// 横に滑る（速さが少しずつ変わる）
			// 速さを揺らしながら横に動く
			// 休み中（タイマーが残っている間）はほとんど動かず、攻撃の少し前から動き出す
			float bossRestMove = (bossAttackTimer > kBossMoveStartFrames) ? 0.1f : 1.0f;
			float redEyeMoveRate = isRedEyeOpen ? kRedEyeMoveRate : 1.0f;
			bossX += bossSpeedX * (1.0f + sinf(ufoMoveTimer * 0.06f) * 0.5f) * bossRestMove * redEyeMoveRate;

			// 画面の端で向きを変える
			if (bossX - bossRadius <= 0.0f) {
				bossSpeedX = (bossPhase == 1) ? 6.0f : (bossPhase == 2) ? 9.0f : 11.0f;
			}

			if (bossX + bossRadius >= 1920.0f) {
				bossSpeedX = (bossPhase == 1) ? -6.0f : (bossPhase == 2) ? -9.0f : -11.0f;
			}

			// 攻撃までのカウントダウン（赤目の間は速く進む）
			bossAttackTimer -= isRedEyeOpen ? kRedEyeTimerStep : 1;

			if (bossAttackTimer <= 0) {
				bossState = 1;
				bossAttackTimer = 45;

				// 近いほうの画面の端から爆撃を始める
				if (bossX < 960.0f) {
					bossSweepDirection = 1.0f;
				}
				else {
					bossSweepDirection = -1.0f;
				}

				// 今回の攻撃を決める（0:通常突進 1:分身突進 2:召喚）
				bossIsCloneCharge = 0;

				// 今回の攻撃をここで決める（同じ攻撃は2回続かない。1回目も完全ランダム。-1 は「まだ攻撃していない」）
				// 形態ごとの攻撃の候補（0:通常突進 1:分身突進 2:召喚 3:連続突進 4:縦レーザーの雨）。行は形態（0行目は使わない）
				// 5:吸い込み＋爆発 6:スナイプ 7:操作反転（この3つは第3形態だけ。第3形態は候補が6つ、ほかの形態は3つ）
				// 8:ひっかき（第2形態だけ。第2形態は候補が4つ）
				static const int kPatternPool[4][7] = { { 0, 0, 0, 0, 0, 0, 0 },{ 0, 1, 2, 0, 0, 0, 0 },{ 3, 1, 2, 8, 3, 3, 0 },{ 4, 3, 2, 5, 6, 7, 0 } };
				static const int kPatternCount[4] = { 3, 3, 4, 6 };
				int pickedPattern = kPatternPool[bossPhase][rand() % kPatternCount[bossPhase]];

				// 第3形態で目が赤いときは、突進（3:連続突進）はしない
				while (pickedPattern == bossPatternIndex || (bossPhase == 3 && isRedEyeOpen && pickedPattern == 3)) {
					pickedPattern = kPatternPool[bossPhase][rand() % kPatternCount[bossPhase]];
				}

				bossPatternIndex = pickedPattern;

				if (bossPatternIndex == 1) {
					bossIsCloneCharge = 1;
				}
				else if (bossPatternIndex == 2) {
					// 召喚（突進ではなく状態5へ）
					bossState = 5;
					bossAttackTimer = 100;
					bossSummonTimer = 0;
					bossSummonCount = 0;
				}
				else if (bossPatternIndex == 3) {
					// 連続突進（今回の突進のあと、あと2回続けて突進する）
					bossChainLeft = 2;
				}
				else if (bossPatternIndex == 4) {
					// 縦レーザーの雨（状態11へ）
					bossState = 11;
					bossRainTimer = 0;
					bossRainStage = 0;
					bossRainFrame = 0;

					for (int rainInitIndex = 0; rainInitIndex < kRainColumns; rainInitIndex++) {
						rainLaneOn[rainInitIndex] = 0;
					}
				}
				else if (bossPatternIndex == 5) {
					// 吸い込み＋爆発（状態12へ）
					bossState = 12;
					bossSuckTimer = 0;
					bossSuckStage = 0;
					bossSuckFrame = 0;

					// 場所は毎回ランダム（プレイヤーのすぐそばは避ける）
					bossSuckTargetX = 960.0f;
					bossSuckTargetY = 540.0f;

				}

				else if (bossPatternIndex == 6) {
					// スナイプ（状態13へ）
					bossState = 13;
					bossSnipeStage = 0;
					bossSnipeFrame = 0;
					bossSnipeShot = 0;
					bossSnipeHit = 0;
					bossSnipeAngle = atan2f(playerY - bossY, playerX - bossX);
				}

				else if (bossPatternIndex == 7) {
					// 操作反転（状態14へ）
					bossState = 14;
					bossFogTimer = 0;
				}

				else if (bossPatternIndex == 8) {
					// ひっかき（状態15へ）
					bossState = 15;
					bossSlapStage = 0;
					bossSlapFrame = 0;
					bossSlapHit = 0;
					bossSlapSideLeft = (playerX < bossX) ? 1 : 0;
				}

			}
		}

		else if (bossState == 1) {

			// 突進準備の最初のフレームの残り時間を、準備の長さとして覚える
			if (bossAttackTimer > bossChargeWarnMax) {
				bossChargeWarnMax = bossAttackTimer;
			}

			bossAttackTimer -= isRedEyeOpen ? kRedEyeAttackStep : 1;

			// 突進の準備中に第3形態の目が赤くなったら、突進せずにやめる（次の攻撃を選び直す）
			if (bossPhase == 3 && isRedEyeOpen && bossAttackTimer <= 0) {
				bossState = 0;
				bossAttackTimer = 30;
				bossChainLeft = 0;
				bossIsCloneCharge = 0;
				bossPatternIndex = -1;
			}

			if (bossAttackTimer <= 0) {

				// 今のプレイヤーの方向に向かって突進する
				// プレイヤーの方向を求める
				float chargeDx = playerX - bossX;
				float chargeDy = playerY - bossY;
				float chargeLength = sqrtf(chargeDx * chargeDx + chargeDy * chargeDy);

				if (chargeLength > 0.0f) {
					// 方向×速さで突進の速度にする
					bossChargeVelocityX = chargeDx / chargeLength * 22.0f;
					bossChargeVelocityY = chargeDy / chargeLength * 22.0f;
				}
				else {
					bossChargeVelocityX = 0.0f;
					bossChargeVelocityY = 22.0f;
				}

				bossState = 2;
				bossTrailTimer = 0;
				bossAttackTimer = 30;

				// 通常突進はプレイヤーの手前ギリギリで止まる（分身つきは今まで通り）
				if (!bossIsCloneCharge) {
					// 止まる距離＝プレイヤーまでの距離 − (ボスの半径＋プレイヤーの半径＋すき間20)
					float stopLength = chargeLength - (bossRadius + playerRadius + 20.0f);
					bossAttackTimer = (int)(stopLength / 22.0f);

					// プレイヤーが近すぎたときも最低1フレームは動く
					if (bossAttackTimer < 1) {
						bossAttackTimer = 1;
					}
				}
				else {
					// プレイヤーの近くまで届く長さにする（近すぎ・遠すぎは調整）
					bossAttackTimer = (int)(chargeLength / 22.0f);

					if (bossAttackTimer < 10) {
						bossAttackTimer = 10;
					}
				}

				if (bossAttackTimer > 100) {
					bossAttackTimer = 100;
				}
				// 突進は画面の端にぶつかるまで進む（端に着いたら終わる。200はそれまでの上限で、画面を横切るのに十分な長さ）
				bossAttackTimer = 200;

				// 爆弾を落とすタイマーをリセット
				bombDropTimer = 0;

				screenShakeTimer = 10;

				// 分身突進のときは、分身を2体出して、3体を左・真ん中・右に分けて突進させる
				// 本体がどの位置になるかはランダム（右から出たり、左から出たりする）
				if (bossIsCloneCharge) {

					// 突進の向きをずらす角度（3体分）
					float cloneAngleOffset[3] = { 0.0f, 0.0f, 0.0f };

					// 左右にずらす角度は毎回ランダム（0.3〜0.79ラジアン）
					cloneAngleOffset[0] = 0.3f + (float)(rand() % 50) / 100.0f;
					cloneAngleOffset[2] = -(0.3f + (float)(rand() % 50) / 100.0f);

					// 本体がどの位置に入るか（0〜2）
					int bossSlotIndex = rand() % 3;

					// プレイヤーに向かう元の向き
					float baseVelocityX = bossChargeVelocityX;
					float baseVelocityY = bossChargeVelocityY;

					int cloneSpawnIndex = 0;

					// 3体分の向きを作る
					for (int slotIndex = 0; slotIndex < 3; slotIndex++) {

						float slotCos = cosf(cloneAngleOffset[slotIndex]);
						float slotSin = sinf(cloneAngleOffset[slotIndex]);

						// 突進の向きを回転させる
						float slotVelocityX = baseVelocityX * slotCos - baseVelocityY * slotSin;
						float slotVelocityY = baseVelocityX * slotSin + baseVelocityY * slotCos;

						if (slotIndex == bossSlotIndex) {

							// 本体
							bossChargeVelocityX = slotVelocityX;
							bossChargeVelocityY = slotVelocityY;
						}
						else {

							// 分身
							bossClones[cloneSpawnIndex].x = bossX;
							bossClones[cloneSpawnIndex].y = bossY;
							bossClones[cloneSpawnIndex].velocityX = slotVelocityX;
							bossClones[cloneSpawnIndex].velocityY = slotVelocityY;
							bossClones[cloneSpawnIndex].isExist = 1;

							cloneSpawnIndex++;
						}
					}

					bossCloneBombCount = 0;
				}

			}
		}

		else if (bossState == 2) {

			// ボスの残像を発生させる
			afterImageTimer++;

			if (afterImageTimer >= 2) {

				afterImageTimer = 0;

				for (int bossAfterSpawnIndex = kMaxPlayerAfterImages;
					bossAfterSpawnIndex < kMaxAfterImages;
					bossAfterSpawnIndex++) {

					if (!afterImages[bossAfterSpawnIndex].isExist) {

						// 移動する前のボスの位置を保存
						afterImages[bossAfterSpawnIndex].x = bossX;
						afterImages[bossAfterSpawnIndex].y = bossY;

						afterImages[bossAfterSpawnIndex].startX = bossX;
						afterImages[bossAfterSpawnIndex].startY = bossY;

						afterImages[bossAfterSpawnIndex].life = kAfterImageLife;
						afterImages[bossAfterSpawnIndex].isExist = 1;

						break;
					}
				}
			}

			// ボスの移動
			float redEyeChargeRate = isRedEyeOpen ? kRedEyeMoveRate : 1.0f;
			bossX += bossChargeVelocityX * redEyeChargeRate;
			bossY += bossChargeVelocityY * redEyeChargeRate;

			// 突進してくるボス本体と分身に当たったらダメージ（ダッシュで避けられる）
			{
				float chargeBodyDx = playerX - bossX;
				float chargeBodyDy = playerY - bossY;

				if (sqrtf(chargeBodyDx * chargeBodyDx + chargeBodyDy * chargeBodyDy) <= bossRadius + playerRadius * 0.7f) {
					damagePlayer(1);
				}

				// 分身には当たり判定をつけない（分身はダメージを与えない。当たるのは本体だけ）
			}

			// 爆弾を落とす
			bombDropTimer++;

			if (bombDropTimer >= 6) {

				bombDropTimer = 0;

				for (int bombSpawnIndex = 0;
					bombSpawnIndex < kMaxBombs;
					bombSpawnIndex++) {

					if (!bombs[bombSpawnIndex].isExist) {

						bombs[bombSpawnIndex].x = bossX - bossChargeVelocityX * 1.5f;
						bombs[bombSpawnIndex].y = bossY - bossChargeVelocityY * 1.5f;
						bombs[bombSpawnIndex].velocityX = 0.0f;
						bombs[bombSpawnIndex].velocityY = 0.0f;
						bombs[bombSpawnIndex].isFalling = 0;
						bombs[bombSpawnIndex].isGlitch = 0;
						bombs[bombSpawnIndex].isHideBody = 0;
						bombs[bombSpawnIndex].isGrowExplosion = (bossPhase == 3) ? 1 : 0;   // 第3形態の突進の爆弾だけ、爆発が小さく始まる

						bombs[bombSpawnIndex].timer = 45;
						bombs[bombSpawnIndex].life = 0;
						bombs[bombSpawnIndex].exploded = 0;
						bombs[bombSpawnIndex].isExist = 1;

						break;
					}
				}
			}

			// 分身の移動
			for (int cloneUpdateIndex = 0; cloneUpdateIndex < kMaxBossClones; cloneUpdateIndex++) {

				if (!bossClones[cloneUpdateIndex].isExist) {
					continue;
				}

				bossClones[cloneUpdateIndex].x += bossClones[cloneUpdateIndex].velocityX;
				bossClones[cloneUpdateIndex].y += bossClones[cloneUpdateIndex].velocityY;

				// 画面の外に出たら消す
				if (bossClones[cloneUpdateIndex].x < 0.0f || bossClones[cloneUpdateIndex].x > 1920.0f ||
					bossClones[cloneUpdateIndex].y < 0.0f || bossClones[cloneUpdateIndex].y > 1180.0f) {

					bossClones[cloneUpdateIndex].isExist = 0;
				}
			}

			// 本物が爆弾を置いたタイミングで、分身は2回に1回だけ後ろに爆弾を置く
			if (bombDropTimer == 0) {

				bossCloneBombCount++;

				if (bossCloneBombCount % 2 == 0) {

					for (int cloneBombIndex = 0; cloneBombIndex < kMaxBossClones; cloneBombIndex++) {

						if (bossClones[cloneBombIndex].isExist) {
							placeMineBomb(
								bossClones[cloneBombIndex].x - bossClones[cloneBombIndex].velocityX * 1.5f,
								bossClones[cloneBombIndex].y - bossClones[cloneBombIndex].velocityY * 1.5f,
								45,
								0);
						}
					}
				}
			}

			// 突進のカウントダウン
			bossAttackTimer--;

			if (bossX - bossRadius < 0.0f ||
				bossX + bossRadius > 1920.0f ||
				bossY - bossRadius < 0.0f ||
				bossY + bossRadius > 1180.0f ||
				bossAttackTimer <= 0) {

				// 画面の外に出ないように戻す
				if (bossX < bossRadius) {
					bossX = bossRadius;
				}
				if (bossX > 1920.0f - bossRadius) {
					bossX = 1920.0f - bossRadius;
				}
				if (bossY < bossRadius) {
					bossY = bossRadius;
				}
				if (bossY > 1180.0f - bossRadius) {
					bossY = 1180.0f - bossRadius;
				}

				afterImageTimer = 0;

				// 分身を消す
				for (int cloneEndIndex = 0; cloneEndIndex < kMaxBossClones; cloneEndIndex++) {
					bossClones[cloneEndIndex].isExist = 0;
				}

				if (bossChainLeft > 0) {
					// 連続突進：まだ残っていれば、硬直に入らずすぐ次の突進の準備へ
					bossChainLeft--;
					bossState = 1;
					bossAttackTimer = 25;
				}
				else {
					// 硬直へ
					bossState = 3;
					bossAttackTimer = 60;
				}
			}
		}

		else if (bossState == 3) {

			bossAttackTimer -= isRedEyeOpen ? kRedEyeAttackStep : 1;

			if (bossAttackTimer <= 0) {
				// 以前はここでグリッチ爆弾を投げる回転攻撃（120フレーム）が入っていた。攻撃の間隔が変わらないよう、そのぶんも待機に足す
				bossState = 0;
				bossAttackTimer = ((bossPhase == 1) ? 180 : (bossPhase == 2) ? 90 : 70) + 120;

				// 大技のあとは長めに休む
				if (bossAfterBigAttack) {
					bossAttackTimer += kBossBigRestFrames;
					bossAfterBigAttack = 0;
				}
			}
		}

		// 召喚（赤い敵を出す）
		else if (bossState == 5) {

			// 画面の上のほうのまん中へ移動する
			bossX += (960.0f - bossX) * 0.08f;
			bossY += (260.0f - bossY) * 0.08f;

			// 一定間隔で赤い敵を出す（4体）
			bossSummonTimer += isRedEyeOpen ? kRedEyeAttackStep : 1;

			if (bossSummonTimer >= 22 && bossSummonCount < 4) {

				bossSummonTimer = 0;
				bossSummonCount++;

				// 空いてる枠に召喚する
				for (int summonSpawnIndex = 0; summonSpawnIndex < kMaxSummons; summonSpawnIndex++) {

					if (!summons[summonSpawnIndex].isExist) {

						// ボスの位置からランダムな向きに飛び出す
						float summonAngle = (float)(rand() % 628) / 100.0f;

						// 第2・第3形態は、ボスの手の紫の玉から出す（左右の手から交互に）
						float summonStartX = bossX;
						float summonStartY = bossY;

						if (bossPhase >= 2) {
							float summonHandX = (bossSummonCount % 2 == 1) ? kBossSummonHandLeftX : kBossSummonHandRightX;
							summonStartX = bossX - 123.0f + summonHandX * kBossSpriteScaleX;
							summonStartY = bossY - 128.0f + kBossSummonHandY * kBossSpriteScaleY;
						}

						summons[summonSpawnIndex].x = summonStartX;
						summons[summonSpawnIndex].y = summonStartY;
						summons[summonSpawnIndex].velocityX = cosf(summonAngle) * 14.0f;
						summons[summonSpawnIndex].velocityY = sinf(summonAngle) * 14.0f;
						summons[summonSpawnIndex].life = 300;
						summons[summonSpawnIndex].isExist = 1;

						screenShakeTimer = 4;

						break;
					}
				}
			}

			bossAttackTimer--;

			if (bossAttackTimer <= 0) {
				// 召喚が終わったら、硬直→回転攻撃へつなぐ
				bossState = 3;
				bossAttackTimer = 60;
			}
		}

		// 回転レーザー（赤い極太レーザーが2本、反対向きに半周する）
		else if (bossState == 6) {

			bossRotLaserTimer++;

			// 画面のまん中へ移動する
			bossX += (kRotLaserCenterX - bossX) * 0.1f;
			bossY += (kRotLaserCenterY - bossY) * 0.1f;

			// 溜めの終わりが近づくと、ボスが震えるように画面が小さく揺れる
			if (bossRotLaserTimer > kRotLaserWarningFrames - 40 &&
				bossRotLaserTimer <= kRotLaserWarningFrames &&
				bossRotLaserTimer % 6 == 0) {
				screenShakeTimer = 3;
			}

			// 発射の瞬間は大きく揺らす
			if (bossRotLaserTimer == kRotLaserWarningFrames + 1) {
				screenShakeTimer = 15;
				nagarezaVoice = Novice::PlayAudio(nagareza, 0, 0.5f);
			}

			// 予告のあと、レーザーが回る
			if (bossRotLaserTimer > kRotLaserWarningFrames) {

				bossRotLaserAngle += bossRotLaserDir * (3.14159265f / (float)kRotLaserFireFrames);

				// 発射したあと10フレームかけて、レーザーが太くなる（見た目と当たり判定を合わせる）
				float rotHitGrow = (float)(bossRotLaserTimer - kRotLaserWarningFrames) / 10.0f;

				if (rotHitGrow > 1.0f) {
					rotHitGrow = 1.0f;
				}

				// 2本のレーザーとプレイヤーの当たり判定
				for (int rotHitIndex = 0; rotHitIndex < 2; rotHitIndex++) {

					float rotHitAngle = bossRotLaserAngle + 3.14159265f * (float)rotHitIndex;
					float rotDirX = cosf(rotHitAngle);
					float rotDirY = sinf(rotHitAngle);

					float rotDx = playerX - bossX;
					float rotDy = playerY - bossY;

					// レーザーの向きにどれだけ進んでいるか／横にどれだけ離れているか
					float rotAlong = rotDx * rotDirX + rotDy * rotDirY;
					float rotSide = -rotDx * rotDirY + rotDy * rotDirX;

					if (!bossRotLaserHit &&
						rotAlong >= 0.0f &&
						rotAlong <= kRotLaserLength &&
						fabsf(rotSide) <= kRotLaserWidth * 0.5f * rotHitGrow + playerRadius) {

						if (damagePlayer(1)) {
							bossRotLaserHit = 1;
						}
					}
				}
			}

			// 回り終わったら、硬直へ
			if (bossRotLaserTimer >= kRotLaserWarningFrames + kRotLaserFireFrames) {
				if (nagarezaVoice != -1) { Novice::StopAudio(nagarezaVoice); nagarezaVoice = -1; }
				bossIsInvincible = 0;
				bossState = 3;
				bossAfterBigAttack = 1;   // 大技のあとは長めに休む
				bossAttackTimer = 60;
			}
		}

		// 十字レーザー（第2形態の大技。＋ → × → 8本同時）
		else if (bossState == 7) {

			bossBigTimer++;

			// 画面のまん中へ移動する
			bossX += (kRotLaserCenterX - bossX) * 0.1f;
			bossY += (kRotLaserCenterY - bossY) * 0.1f;

			if (bossBigTimer <= kBigChargeFrames) {

				// 溜めの終わりが近づくと画面が小さく揺れる
				if (bossBigTimer > kBigChargeFrames - 40 && bossBigTimer % 6 == 0) {
					screenShakeTimer = 3;
				}
			}
			else {

				int crossTime = bossBigTimer - kBigChargeFrames - 1;
				int crossWave = crossTime / (kCrossWarnFrames + kCrossFireFrames);
				int crossInWave = crossTime % (kCrossWarnFrames + kCrossFireFrames);

				// 3回目（回転するレーザー）は、1・2回目より長く出す
				if (crossWave >= 2) {
					crossWave = 2;
					crossInWave = crossTime - 2 * (kCrossWarnFrames + kCrossFireFrames);
				}

				if (crossTime < kCrossTotalFrames) {

					// レーザーが出る瞬間
					if (crossInWave == kCrossWarnFrames) {
						screenShakeTimer = 12;
						bossBigHit = 0;
						if (crossWave == 2) { nagarezaVoice = Novice::PlayAudio(nagareza, 0, 0.5f); }
						else { Novice::PlayAudio(reza, 0, 0.5f); }
					}

					if (crossInWave >= kCrossWarnFrames) {

						int crossBeamCount = (crossWave == 2) ? 8 : 4;

						for (int crossHitIndex = 0; crossHitIndex < crossBeamCount; crossHitIndex++) {

							if (!bossBigHit && isPlayerInBeam(crossBeamAngle(crossWave, crossHitIndex, crossInWave), kCrossLaserWidth * 0.5f)) {

								if (damagePlayer(1)) {
									bossBigHit = 1;
								}
							}
						}
					}
				}
			}

			// 3回出し終わったら、硬直へ
			if (bossBigTimer >= kBigChargeFrames + kCrossTotalFrames) {
				if (nagarezaVoice != -1) { Novice::StopAudio(nagarezaVoice); nagarezaVoice = -1; }
				bossIsInvincible = 0;
				bossState = 3;
				bossAfterBigAttack = 1;   // 大技のあとは長めに休む
				bossAttackTimer = 60;
			}
		}

		// バリア爆発（第3形態の大技。すき間のある衝撃の輪が何重にも広がる）
		else if (bossState == 8) {

			bossBigTimer++;

			bossX += (kRotLaserCenterX - bossX) * 0.1f;
			bossY += (kRotLaserCenterY - bossY) * 0.1f;

			if (bossBigTimer > kBigChargeFrames - 40 && bossBigTimer <= kBigChargeFrames && bossBigTimer % 6 == 0) {
				screenShakeTimer = 3;
			}

			for (int blastIndex = 0; blastIndex < kBlastRings; blastIndex++) {

				// この輪が出てから何フレーム経ったか
				int blastAge = bossBigTimer - (kBigChargeFrames + blastIndex * kBlastRingInterval);

				if (blastAge == 0) {
					screenShakeTimer = 10;
				}

				if (blastAge > 0) {

					float blastRadius = 60.0f + (float)blastAge * kBlastRingSpeed;

					float blastDx = playerX - bossX;
					float blastDy = playerY - bossY;
					float blastDist = sqrtf(blastDx * blastDx + blastDy * blastDy);

					// すき間の向きとの角度の差
					float blastDiff = atan2f(blastDy, blastDx) - blastGapAngle[blastIndex];

					while (blastDiff > 3.14159265f) {
						blastDiff -= 6.2831853f;
					}

					while (blastDiff < -3.14159265f) {
						blastDiff += 6.2831853f;
					}

					// 輪に重なっていて、すき間の外にいたら当たり
					if (!blastRingHit[blastIndex] &&
						fabsf(blastDist - blastRadius) <= kBlastRingThickness * 0.5f + playerRadius &&
						fabsf(blastDiff) > kBlastGapHalf) {

						if (damagePlayer(1)) {
							blastRingHit[blastIndex] = 1;
						}
					}
				}
			}

			// 全部の輪が画面の外へ出たら、硬直へ
			if (bossBigTimer >= kBigChargeFrames + (kBlastRings - 1) * kBlastRingInterval + 150) {
				bossIsInvincible = 0;
				bossState = 3;
				bossAfterBigAttack = 1;   // 大技のあとは長めに休む
				bossAttackTimer = 60;
			}
		}

		// 反射レーザー（第3形態の大技。画面の端で跳ね返るレーザーが、3回・だんだん増えて出る）
		else if (bossState == 10) {

			bossBigTimer++;

			// 画面のまん中へ移動する
			bossX += (kRotLaserCenterX - bossX) * 0.1f;
			bossY += (kRotLaserCenterY - bossY) * 0.1f;

			// 溜めの終わりが近づくと画面が小さく揺れる
			if (bossBigTimer > kBigChargeFrames - 40 && bossBigTimer <= kBigChargeFrames && bossBigTimer % 6 == 0) {
				screenShakeTimer = 3;
			}

			if (bossBigTimer > kBigChargeFrames) {

				int reflectTime = bossBigTimer - kBigChargeFrames - 1;
				int reflectWave = reflectTime / (kReflectWarnFrames + kReflectFireFrames);
				int reflectInWave = reflectTime % (kReflectWarnFrames + kReflectFireFrames);

				if (reflectWave < kReflectWaves) {

					// 予告が始まるときに、本数と向きを決める
					// 本数は回を重ねるごとに2本ずつ増える（3本、5本、7本、9本、11本）
					// 向きはランダムだが、プレイヤーが入れる隙間ができるまで決め直す
					if (reflectInWave == 0) {

						reflectActiveCount = reflectWave * 2 + 3;

						int reflectTryCount = 0;

						for (;;) {

							for (int reflectSetIndex = 0; reflectSetIndex < reflectActiveCount; reflectSetIndex++) {
								reflectAngle[reflectSetIndex] = (float)(rand() % 6283) / 1000.0f - 3.1415f;
							}

							if (reflectHasGap(reflectActiveCount)) {
								break;
							}

							reflectTryCount++;

							// 何回決め直しても隙間ができないときは、本数を2本減らす
							if (reflectTryCount >= 40) {

								if (reflectActiveCount <= 1) {
									break;
								}

								reflectActiveCount -= 2;

								if (reflectActiveCount < 1) {
									reflectActiveCount = 1;
								}

								reflectTryCount = 0;
							}
						}
					}

					int reflectCount = reflectActiveCount;

					// レーザーが出る瞬間
					if (reflectInWave == kReflectWarnFrames) {
						screenShakeTimer = 12;
						bossBigHit = 0;
						Novice::PlayAudio(reza, 0, 0.5f);
					}

					// レーザーが出ている間の当たり判定
					if (reflectInWave >= kReflectWarnFrames) {

						for (int reflectHitIndex = 0; reflectHitIndex < reflectCount; reflectHitIndex++) {

							float hitPathX[kReflectBounces + 2];
							float hitPathY[kReflectBounces + 2];

							calcReflectPath(reflectAngle[reflectHitIndex], hitPathX, hitPathY);

							for (int reflectSegIndex = 0; reflectSegIndex <= kReflectBounces; reflectSegIndex++) {

								if (!bossBigHit &&
									distPlayerToSegment(hitPathX[reflectSegIndex], hitPathY[reflectSegIndex], hitPathX[reflectSegIndex + 1], hitPathY[reflectSegIndex + 1])
									<= kReflectLaserWidth * 0.5f + playerRadius) {

									if (damagePlayer(1)) {
										bossBigHit = 1;
									}
								}
							}
						}
					}
				}
			}

			// 3回出し終わったら、硬直へ
			if (bossBigTimer >= kBigChargeFrames + kReflectWaves * (kReflectWarnFrames + kReflectFireFrames)) {
				bossIsInvincible = 0;
				bossState = 3;
				bossAfterBigAttack = 1;   // 大技のあとは長めに休む
				bossAttackTimer = 60;
			}
		}

		// 全画面ビーム（第3形態の大技。画面の下の左か右の安全地帯だけが安全）
		else if (bossState == 9) {

			bossBigTimer++;

			bossX += (kRotLaserCenterX - bossX) * 0.1f;
			bossY += (kRotLaserCenterY - bossY) * 0.1f;

			if (bossBigTimer > kFullBeamChargeFrames - 40 && bossBigTimer <= kFullBeamChargeFrames && bossBigTimer % 6 == 0) {
				screenShakeTimer = 3;
			}

			// 発射の瞬間
			if (bossBigTimer == kFullBeamChargeFrames + 1) {
				screenShakeTimer = 30;
				bossBigHit = 0;
				Novice::PlayAudio(reza, 0, 0.5f);
			}

			// 発射中に、安全地帯の外にいたら当たり
			if (bossBigTimer > kFullBeamChargeFrames && bossBigTimer <= kFullBeamChargeFrames + kFullBeamFireFrames) {

				float fullSafeX = (fullBeamSafeSide == 0) ? 0.0f : 1920.0f - kFullBeamSafeW;
				float fullSafeY = 1180.0f - kFullBeamSafeH;

				bool isInSafe =
					playerX >= fullSafeX && playerX <= fullSafeX + kFullBeamSafeW &&
					playerY >= fullSafeY && playerY <= fullSafeY + kFullBeamSafeH;

				if (!bossBigHit && !isInSafe) {

					if (damagePlayer(1)) {
						bossBigHit = 1;
					}
				}
			}

			// 終わったら、硬直へ
			if (bossBigTimer >= kFullBeamChargeFrames + kFullBeamFireFrames + 30) {
				bossIsInvincible = 0;
				bossState = 3;
				bossAfterBigAttack = 1;   // 大技のあとは長めに休む
				bossAttackTimer = 60;
			}
		}

		// 縦レーザーの雨（第3形態。予告のあと、レーンごとに上からレーザーが落ちる）
		else if (bossState == 11) {

			// 画面の上のほうのまん中へ移動する
			bossX += (960.0f - bossX) * 0.08f;
			bossY += (260.0f - bossY) * 0.08f;

			int rainWaveLength = kRainWarnFrames + kRainFireFrames + kRainGapFrames;
			int rainTime = bossRainTimer - kRainChargeFrames;

			if (rainTime < 0) {

				// 最初の溜め
				bossRainStage = 0;
				bossRainFrame = bossRainTimer;
			}
			else {

				int rainWave = rainTime / rainWaveLength;
				bossRainFrame = rainTime % rainWaveLength;

				if (bossRainFrame < kRainWarnFrames) {
					bossRainStage = 1;
				}
				else if (bossRainFrame < kRainWarnFrames + kRainFireFrames) {
					bossRainStage = 2;
				}
				else {
					bossRainStage = 3;
				}

				if (rainWave < kRainWaves) {

					// 波の最初に、レーザーが落ちるレーンを決める（5本、6本、7本とだんだん増える）
					if (bossRainFrame == 0) {

						for (int rainClearIndex = 0; rainClearIndex < kRainColumns; rainClearIndex++) {
							rainLaneOn[rainClearIndex] = 0;
						}

						// まず、プレイヤーがいるレーンを必ず入れる（その場にとどまらせない）
						int rainPlayerLane = (int)(playerX / kRainColumnWidth);

						if (rainPlayerLane < 0) {
							rainPlayerLane = 0;
						}
						if (rainPlayerLane > kRainColumns - 1) {
							rainPlayerLane = kRainColumns - 1;
						}

						rainLaneOn[rainPlayerLane] = 1;

						int rainWantCount = 5 + rainWave;
						int rainPlaced = 1;
						int rainTry = 0;

						while (rainPlaced < rainWantCount && rainTry < 100) {

							int rainPickLane = rand() % kRainColumns;
							rainTry++;

							if (!rainLaneOn[rainPickLane]) {
								rainLaneOn[rainPickLane] = 1;
								rainPlaced++;
							}
						}
					}

					// 発射の最初に画面をゆらす
					if (bossRainFrame == kRainWarnFrames) {
						screenShakeTimer = 8;
						Novice::PlayAudio(reza, 0, 0.5f);
					}

					// 発射中：レーザーのレーンの中にいたらダメージ（ダッシュで避けられる）
					if (bossRainStage == 2) {

						for (int rainHitIndex = 0; rainHitIndex < kRainColumns; rainHitIndex++) {

							if (!rainLaneOn[rainHitIndex]) {
								continue;
							}

							float rainLaneCenter = ((float)rainHitIndex + 0.5f) * kRainColumnWidth;

							if (fabsf(playerX - rainLaneCenter) <= kRainColumnWidth * 0.45f + playerRadius * 0.5f) {
								damagePlayer(1);
							}
						}
					}
				}
			}

			bossRainTimer++;

			// 全部落とし終わったら、硬直へ
			if (bossRainTimer >= kRainChargeFrames + kRainWaves * rainWaveLength) {
				bossState = 3;
				bossAttackTimer = 60;
			}
		}

		// 吸い込み＋爆発（第3形態。ボスがプレイヤーを引き寄せて、そのあと自分のまわりを爆発させる）
		else if (bossState == 12) {

			// 決めた場所（画面のまん中）へ移動する
			bossX += (bossSuckTargetX - bossX) * 0.08f;
			bossY += (bossSuckTargetY - bossY) * 0.08f;

			int suckTime = bossSuckTimer - kSuckChargeFrames;

			if (suckTime < 0) {

				// 最初の溜め
				bossSuckStage = 0;
				bossSuckFrame = bossSuckTimer;
			}
			else if (suckTime < kSuckPullFrames) {

				// 引き寄せ（ダッシュ中は、あとのダッシュ移動で位置が上書きされるので、ダッシュで抜け出せる）
				bossSuckStage = 1;
				bossSuckFrame = suckTime;

				if (!isPlayerDead) {

					float suckDx = bossX - playerX;
					float suckDy = bossY - playerY;
					float suckLength = sqrtf(suckDx * suckDx + suckDy * suckDy);

					// 引き寄せる強さは、だんだん強くなる
					float suckRate = (float)suckTime / (float)kSuckPullFrames;
					float suckPower = kSuckPullMin + (kSuckPullMax - kSuckPullMin) * suckRate;

					// ボスに重なるところまでは引き寄せない
					if (suckLength > bossRadius) {
						playerX += suckDx / suckLength * suckPower;
						playerY += suckDy / suckLength * suckPower;
					}
				}
			}
			else {

				// 爆発
				bossSuckStage = 2;
				bossSuckFrame = suckTime - kSuckPullFrames;

				if (bossSuckFrame == 0) {
					screenShakeTimer = 25;
					Novice::PlayAudio(suckBlastSound, 0, 0.5f);   // 吸い込みの最後の爆発音
				}

				// 爆発の最初の数フレームだけ、範囲の中にいたらダメージ（ダッシュで避けられる）
				if (bossSuckFrame < kSuckBlastHitFrames) {

					float blastDx = playerX - bossX;
					float blastDy = playerY - bossY;
					float blastLength = sqrtf(blastDx * blastDx + blastDy * blastDy);

					if (blastLength < kSuckBlastRadius + playerRadius * 0.5f) {
						damagePlayer(1);
					}
				}
			}


			bossSuckTimer++;

			// 吐き出しが終わったら、硬直へ
			if (bossSuckTimer >= kSuckChargeFrames + kSuckPullFrames + kSuckBlastFrames) {
				bossState = 3;
				bossAttackTimer = 60;
			}
		}

		// スナイプ（第3形態。線でプレイヤーを狙って、ロックオンしたらレーザーを撃つ）
		else if (bossState == 13) {

			// 画面の上のまん中へ移動する（そこから狙う）
			bossX += (960.0f - bossX) * 0.08f;
			bossY += (260.0f - bossY) * 0.08f;

			// 赤目の間は速くなる（ロックオンと発射の長さは、避けられるようにそのまま）
			bool isSnipeSpeedUp = isRedEyeOpen && bossSnipeStage != 2 && bossSnipeStage != 3;
			bossSnipeFrame += isSnipeSpeedUp ? kRedEyeAttackStep : 1;

			if (bossSnipeStage == 0) {

				// 最初の溜め
				if (bossSnipeFrame >= kSnipeChargeFrames) {
					bossSnipeStage = 1;
					bossSnipeFrame = 0;
					bossSnipeAngle = atan2f(playerY - bossY, playerX - bossX);
				}
			}
			else if (bossSnipeStage == 1) {

				// 線がプレイヤーを追いかける（少し遅れてついてくる）
				float snipeTargetAngle = atan2f(playerY - bossY, playerX - bossX);
				float snipeAngleDiff = snipeTargetAngle - bossSnipeAngle;

				while (snipeAngleDiff > 3.14159265f) {
					snipeAngleDiff -= 6.2831853f;
				}
				while (snipeAngleDiff < -3.14159265f) {
					snipeAngleDiff += 6.2831853f;
				}

				bossSnipeAngle += snipeAngleDiff * 0.10f;

				if (bossSnipeFrame >= kSnipeTrackFrames - bossSnipeShot * kSnipeTrackStep) {
					bossSnipeStage = 2;
					bossSnipeFrame = 0;
				}
			}
			else if (bossSnipeStage == 2) {

				// ロックオン（線が止まる。この間に線の外へ逃げる）
				if (bossSnipeFrame >= kSnipeLockFrames) {

					bossSnipeStage = 3;
					bossSnipeFrame = 0;
					bossSnipeHit = 0;
					screenShakeTimer = 12;
					Novice::PlayAudio(reza, 0, 0.5f);

				}
			}
			else if (bossSnipeStage == 3) {

				// 発射：レーザーに当たったらダメージ（ダッシュで避けられる）
				if (!bossSnipeHit && isPlayerInBeam(bossSnipeAngle, kSnipeBeamHalfWidth)) {

					if (damagePlayer(1)) {
						bossSnipeHit = 1;
					}
				}

				if (bossSnipeFrame >= kSnipeFireFrames) {
					bossSnipeStage = 4;
					bossSnipeFrame = 0;
				}
			}
			else {

				// 次の狙いまでの間
				if (bossSnipeFrame >= kSnipeGapFrames) {

					bossSnipeShot++;

					if (bossSnipeShot >= kSnipeShots) {

						// 全部撃ったら、硬直へ
						bossState = 3;
						bossAttackTimer = 60;
					}
					else {
						bossSnipeStage = 1;
						bossSnipeFrame = 0;
					}
				}
			}
		}

		// 操作反転（第3形態。ボスが黒いもやを扇形に飛ばす。もやに触れると操作が逆になる）
		else if (bossState == 14) {

			// 画面の上のまん中へ移動する
			bossX += (960.0f - bossX) * 0.08f;
			bossY += (260.0f - bossY) * 0.08f;

			int fogWaveTime = bossFogTimer - kFogChargeFrames;

			// もやを飛ばす（プレイヤーのほうへ、扇形に）
			if (fogWaveTime >= 0 && fogWaveTime % kFogWaveInterval == 0 && fogWaveTime / kFogWaveInterval < kFogWaves) {

				float fogAimAngle = atan2f(playerY - bossY, playerX - bossX);

				for (int fogMakeArm = 0; fogMakeArm < kFogCount; fogMakeArm++) {

					float fogAngle = fogAimAngle + ((float)fogMakeArm - (float)(kFogCount - 1) * 0.5f) * kFogSpread;

					for (int fogMakeIndex = 0; fogMakeIndex < kMaxFogs; fogMakeIndex++) {

						if (!fogClouds[fogMakeIndex].isExist) {

							fogClouds[fogMakeIndex].isExist = 1;
							fogClouds[fogMakeIndex].x = bossX;
							fogClouds[fogMakeIndex].y = bossY;
							fogClouds[fogMakeIndex].velocityX = cosf(fogAngle) * kFogSpeed;
							fogClouds[fogMakeIndex].velocityY = sinf(fogAngle) * kFogSpeed;
							fogClouds[fogMakeIndex].life = kFogLife;
							break;
						}
					}
				}
			}

			bossFogTimer++;

			// 最後のもやを飛ばしてから少したったら、硬直へ
			if (bossFogTimer >= kFogChargeFrames + kFogWaveInterval * (kFogWaves - 1) + 30) {
				bossState = 3;
				bossAttackTimer = 60;
			}
		}

		// ひっかき（第2形態。3枚目で止まって構え → 超高速でプレイヤーに近づき → 4〜7枚目で手を振る。手が当たり判定）
		else if (bossState == 15) {

			bossSlapFrame++;

			if (bossSlapStage == 0) {

				// 3枚目で止まって構える（手が向く側だけ、プレイヤーのいる側に合わせる）
				bossSlapSideLeft = (playerX < bossX) ? 1 : 0;

				if (bossSlapFrame >= kSlapWindupFrames) {
					bossSlapStage = 1;
					bossSlapFrame = 0;
				}
			}
			else if (bossSlapStage == 1) {

				// 超高速で、手がプレイヤーに届く位置へ近づく
				float slapTargetX = playerX + (bossSlapSideLeft ? kSlapStopOffsetX : -kSlapStopOffsetX);
				float slapTargetY = playerY - kSlapStopOffsetY;

				if (slapTargetX < bossRadius) { slapTargetX = bossRadius; }
				if (slapTargetX > 1920.0f - bossRadius) { slapTargetX = 1920.0f - bossRadius; }
				if (slapTargetY < bossRadius) { slapTargetY = bossRadius; }
				if (slapTargetY > 1180.0f - bossRadius) { slapTargetY = 1180.0f - bossRadius; }

				float slapDx = slapTargetX - bossX;
				float slapDy = slapTargetY - bossY;
				float slapLength = sqrtf(slapDx * slapDx + slapDy * slapDy);

				if (slapLength <= kSlapDashSpeed || bossSlapFrame >= kSlapDashMaxFrames) {

					// 着いたら、その場でひっかく
					bossX = slapTargetX;
					bossY = slapTargetY;
					bossSlapStage = 2;
					bossSlapFrame = 0;
					bossSlapHit = 0;
				}
				else {
					bossX += slapDx / slapLength * kSlapDashSpeed;
					bossY += slapDy / slapLength * kSlapDashSpeed;
				}
			}
			else {

				int slapSwingFrame = getSlapSwingFrame(bossSlapFrame);

				// 手が下りてくる瞬間に画面を揺らす
				if (bossSlapFrame == 14) {
					screenShakeTimer = 10;
				}

				// 手の当たり判定（コマの中の位置を、画面の位置に直して、プレイヤーの丸と重なっているか調べる）
				const float* slapRect = kSlapHandRect[slapSwingFrame];

				if (!bossSlapHit && slapRect[1] > slapRect[0]) {

					float slapLocalLeft = slapRect[0];
					float slapLocalRight = slapRect[1];

					// 手が右側のときは、絵が左右反転しているので、位置も反転させる
					if (!bossSlapSideLeft) {
						slapLocalLeft = 128.0f - slapRect[1];
						slapLocalRight = 128.0f - slapRect[0];
					}

					float slapHandLeft = bossX - kSlapDrawLeft + slapLocalLeft * kSlapScaleX;
					float slapHandRight = bossX - kSlapDrawLeft + slapLocalRight * kSlapScaleX;
					float slapHandTop = bossY - kSlapDrawTop + slapRect[2] * kSlapScaleY;
					float slapHandBottom = bossY - kSlapDrawTop + slapRect[3] * kSlapScaleY;

					// 四角の中でプレイヤーにいちばん近い点
					float slapNearX = playerX;
					float slapNearY = playerY;

					if (slapNearX < slapHandLeft) { slapNearX = slapHandLeft; }
					if (slapNearX > slapHandRight) { slapNearX = slapHandRight; }
					if (slapNearY < slapHandTop) { slapNearY = slapHandTop; }
					if (slapNearY > slapHandBottom) { slapNearY = slapHandBottom; }

					float slapHitDx = playerX - slapNearX;
					float slapHitDy = playerY - slapNearY;

					if (sqrtf(slapHitDx * slapHitDx + slapHitDy * slapHitDy) <= playerRadius * 0.7f) {

						if (damagePlayer(1)) {
							bossSlapHit = 1;
							Novice::PlayAudio(bintaSound, 0, 0.5f);
						}
					}
				}

				// ひっかき終わったら、硬直へ
				if (bossSlapFrame >= kSlapSwingFrames) {
					bossState = 3;
					bossAttackTimer = 60;
				}
			}
		}

		// ボスの突進準備中にオーラを大きくする
		if (bossState == 1) {
			bossAuraRadius += 2.0f;

			if (bossAuraRadius > 100.0f) {
				bossAuraRadius = 100.0f;
			}

			bossAuraAlpha += 0.03f;

			if (bossAuraAlpha > 1.0f) {
				bossAuraAlpha = 1.0f;
			}
		}
		else {
			bossAuraRadius = 0.0f;
			bossAuraAlpha = 0.0f;
		}

		// もやの更新（触れると操作反転。ダッシュ中は触れない）
		for (int fogUpdateIndex = 0; fogUpdateIndex < kMaxFogs; fogUpdateIndex++) {

			if (!fogClouds[fogUpdateIndex].isExist) {
				continue;
			}

			fogClouds[fogUpdateIndex].x += fogClouds[fogUpdateIndex].velocityX;
			fogClouds[fogUpdateIndex].y += fogClouds[fogUpdateIndex].velocityY;
			fogClouds[fogUpdateIndex].velocityX *= kFogFriction;
			fogClouds[fogUpdateIndex].velocityY *= kFogFriction;
			fogClouds[fogUpdateIndex].life--;

			if (fogClouds[fogUpdateIndex].life <= 0 ||
				fogClouds[fogUpdateIndex].x < -150.0f || fogClouds[fogUpdateIndex].x > 2070.0f ||
				fogClouds[fogUpdateIndex].y < -150.0f || fogClouds[fogUpdateIndex].y > 1230.0f) {

				fogClouds[fogUpdateIndex].isExist = 0;
				continue;
			}

			if (isPlayerDead || dashMoveTimer > 0) {
				continue;
			}

			float fogHitDx = playerX - fogClouds[fogUpdateIndex].x;
			float fogHitDy = playerY - fogClouds[fogUpdateIndex].y;
			float fogHitRange = kFogRadius + playerRadius * 0.5f;

			if (fogHitDx * fogHitDx + fogHitDy * fogHitDy < fogHitRange * fogHitRange) {

				// 操作反転になる（もう反転しているときは、続く時間が延びる）
				playerReverseTimer = kReverseFrames;
			}
		}

		// 操作反転の残り時間
		if (isPlayerDead) {
			playerReverseTimer = 0;
		}
		else if (playerReverseTimer > 0) {
			playerReverseTimer--;
		}

		// 召喚された敵（赤）の更新
		for (int summonUpdateIndex = 0; summonUpdateIndex < kMaxSummons; summonUpdateIndex++) {

			if (!summons[summonUpdateIndex].isExist) {
				continue;
			}

			// 飛び出したあとは、ゆっくりプレイヤーに近づく
			summons[summonUpdateIndex].velocityX *= 0.9f;
			summons[summonUpdateIndex].velocityY *= 0.9f;

			float summonDx = playerX - summons[summonUpdateIndex].x;
			float summonDy = playerY - summons[summonUpdateIndex].y;
			float summonLength = sqrtf(summonDx * summonDx + summonDy * summonDy);

			summons[summonUpdateIndex].x += summons[summonUpdateIndex].velocityX;
			summons[summonUpdateIndex].y += summons[summonUpdateIndex].velocityY;

			if (summonLength > 0.0f) {
				summons[summonUpdateIndex].x += summonDx / summonLength * 2.5f;
				summons[summonUpdateIndex].y += summonDy / summonLength * 2.5f;
			}

			// 放っておくと自爆する
			summons[summonUpdateIndex].life--;

			if (summons[summonUpdateIndex].life <= 0) {
				// 赤くなる演出が終わったらすぐ爆発する（爆発前の黒い丸は出さない）
				placeMineBomb(summons[summonUpdateIndex].x, summons[summonUpdateIndex].y, 1, 1);
				summons[summonUpdateIndex].isExist = 0;
			}
		}

		// currentFrameのカウント
		if (isCurrentFrameCount)
		{
			if (currentFrame < 150)
			{
				currentFrame++;
			}
			else
			{
				currentFrame = 150;
				isCurrentFrameCount = 0;
			}
		}

		// クールダウン
		if (dashCooldown > 0) {
			dashCooldown--;
		}

		if (dashStunTimer > 0) {
			dashStunTimer--;
		}

		// ダッシュ移動
		if (dashMoveTimer > 0) {

			dashMoveTimer--;

			float t = 1.0f - (float)dashMoveTimer / kDashMoveFrames;

			playerX = dashStartX + (dashTargetX - dashStartX) * t;
			playerY = dashStartY + (dashTargetY - dashStartY) * t;
		}

		// 入力方向
		float moveX = Controller::GetLeftStickX();
		float moveY = Controller::GetLeftStickY();

		// 十字ボタン入力
		if (Controller::IsDown(kPadButton0)) moveY -= 1.0f;
		if (Controller::IsDown(kPadButton1)) moveY += 1.0f;
		if (Controller::IsDown(kPadButton2)) moveX -= 1.0f;
		if (Controller::IsDown(kPadButton3)) moveX += 1.0f;

		if (keys[DIK_W]) moveY -= 1.0f;
		if (keys[DIK_S]) moveY += 1.0f;
		if (keys[DIK_A]) moveX -= 1.0f;
		if (keys[DIK_D]) moveX += 1.0f;

		// やられている間は動けない
		if (isPlayerDead) {
			moveX = 0.0f;
			moveY = 0.0f;
		}

		// 操作反転中は、上下左右が逆になる
		if (playerReverseTimer > 0) {
			moveX = -moveX;
			moveY = -moveY;
		}

		// 攻撃タイプ切り替え
		int attackTypeBeforeSwitch = attackType;

		if (keys[DIK_1] && !preKeys[DIK_1]) {
			attackType = 1;
		}

		if (keys[DIK_2] && !preKeys[DIK_2]) {
			attackType = 2;
		}

		// コントローラーはXボタンで切り替える（弾 ⇔ レーザー）
		if (Controller::IsPressed(kPadButton12)) {
			attackType = (attackType == 1) ? 2 : 1;
		}

		if (attackSwitchFlashTimer > 0) {
			attackSwitchFlashTimer--;
		}

		if (attackType != attackTypeBeforeSwitch) {
			hasSwitchedAttack = 1;
			attackSwitchFlashTimer = 20;
		}

		if (moveX != 0.0f || moveY != 0.0f) {

			playerAngle = atan2f(moveY, moveX);

			if (dashStunTimer == 0) {

				float len = sqrtf(moveX * moveX + moveY * moveY);

				if (len > 0.0f) {
					playerX += (moveX / len) * speed;
					playerY += (moveY / len) * speed;
				}
			}
		}

		// プレイヤーの「後ろ」の向きを更新する
		updateBehindDir(playerX, playerY);

		int bossAllyTotalNow = 0;

		for (int bossAllyTotalIndex = 0; bossAllyTotalIndex < kMaxStageEnemies; bossAllyTotalIndex++) {
			if (stageEnemies[bossAllyTotalIndex].isExist && stageEnemies[bossAllyTotalIndex].isAlly) {
				bossAllyTotalNow++;
			}
		}

		// 画面に表示する仲間の数
		allyCount = bossAllyTotalNow;

		// 仲間の更新処理（プレイヤーの後ろについていき、ボスに向かって弾を撃つ）
		int bossAllyUpdateIndex = 0;

		for (int allyUpdateIndex = 0; allyUpdateIndex < kMaxStageEnemies; allyUpdateIndex++) {

			if (!stageEnemies[allyUpdateIndex].isExist || !stageEnemies[allyUpdateIndex].isAlly) {
				continue;
			}

			// プレイヤーの後ろの群れの定位置に向かってついていく
			float allySlotX = 0.0f;
			float allySlotY = 0.0f;
			getAllySlot(bossAllyUpdateIndex, bossAllyTotalNow, playerX, playerY, allySlotX, allySlotY);

			float allyFollowRate = getAllyFollowRate(bossAllyUpdateIndex);
			float allyFollowX = (allySlotX - stageEnemies[allyUpdateIndex].x) * allyFollowRate;
			float allyFollowY = (allySlotY - stageEnemies[allyUpdateIndex].y) * allyFollowRate;

			float allyFollowLength = sqrtf(allyFollowX * allyFollowX + allyFollowY * allyFollowY);

			if (allyFollowLength > 16.0f) {
				allyFollowX = allyFollowX / allyFollowLength * 16.0f;
				allyFollowY = allyFollowY / allyFollowLength * 16.0f;
			}

			stageEnemies[allyUpdateIndex].x += allyFollowX;
			stageEnemies[allyUpdateIndex].y += allyFollowY;

			// 弾を撃つタイマー
			stageEnemies[allyUpdateIndex].shootTimer--;

			if (stageEnemies[allyUpdateIndex].shootTimer <= 0) {

				stageEnemies[allyUpdateIndex].shootTimer = 50 + rand() % 40;

				for (int allyBulletSpawnIndex = 0; allyBulletSpawnIndex < kMaxAllyBullets; allyBulletSpawnIndex++) {

					if (!allyBullets[allyBulletSpawnIndex].isExist) {

						float shootDx = bossX - stageEnemies[allyUpdateIndex].x;
						float shootDy = bossY - stageEnemies[allyUpdateIndex].y;
						float shootLength = sqrtf(shootDx * shootDx + shootDy * shootDy);

						if (shootLength > 0.0f) {
							allyBullets[allyBulletSpawnIndex].x = stageEnemies[allyUpdateIndex].x;
							allyBullets[allyBulletSpawnIndex].y = stageEnemies[allyUpdateIndex].y;
							allyBullets[allyBulletSpawnIndex].velocityX = shootDx / shootLength * kAllyBulletSpeed;
							allyBullets[allyBulletSpawnIndex].velocityY = shootDy / shootLength * kAllyBulletSpeed;
							allyBullets[allyBulletSpawnIndex].isExist = 1;
						}

						break;
					}
				}
			}

			bossAllyUpdateIndex++;
		}

		// 仲間の弾の更新処理（ボスに向かって少し曲がる）
		for (int allyBulletUpdateIndex = 0; allyBulletUpdateIndex < kMaxAllyBullets; allyBulletUpdateIndex++) {

			if (!allyBullets[allyBulletUpdateIndex].isExist) {
				continue;
			}

			float bulletDx = bossX - allyBullets[allyBulletUpdateIndex].x;
			float bulletDy = bossY - allyBullets[allyBulletUpdateIndex].y;
			float bulletLength = sqrtf(bulletDx * bulletDx + bulletDy * bulletDy);

			if (bulletLength > 0.0f) {

				float turnX = allyBullets[allyBulletUpdateIndex].velocityX + bulletDx / bulletLength * kAllyBulletSpeed * 0.25f;
				float turnY = allyBullets[allyBulletUpdateIndex].velocityY + bulletDy / bulletLength * kAllyBulletSpeed * 0.25f;
				float turnLength = sqrtf(turnX * turnX + turnY * turnY);

				if (turnLength > 0.0f) {
					allyBullets[allyBulletUpdateIndex].velocityX = turnX / turnLength * kAllyBulletSpeed;
					allyBullets[allyBulletUpdateIndex].velocityY = turnY / turnLength * kAllyBulletSpeed;
				}
			}

			allyBullets[allyBulletUpdateIndex].x += allyBullets[allyBulletUpdateIndex].velocityX;
			allyBullets[allyBulletUpdateIndex].y += allyBullets[allyBulletUpdateIndex].velocityY;

			// ボスに当たったら火花を出して消える
			float hitDx = bossX - allyBullets[allyBulletUpdateIndex].x;
			float hitDy = bossY - allyBullets[allyBulletUpdateIndex].y;

			// バリアがあるときは、バリアの外側で当たる
			float allyBarrierPad = (bossBarrier > 0) ? kBossBarrierExtraRadius : 0.0f;

			if (hitDx * hitDx + hitDy * hitDy < (bossRadius + 8.0f + allyBarrierPad) * (bossRadius + 8.0f + allyBarrierPad)) {

				// バリアに当たったら、バリアが見えるようになる
				if (bossBarrier > 0) {
					barrierHitTimer = kBarrierShowFrames;
				}

				// ボスのシールドを減らす（無敵中・バリア中は減らさない）
				if (bossShield > 0 && !bossIsInvincible && bossBarrier <= 0) {
					bossShield -= 1;
					spawnDamagePopup(kAllyPopupValue);

					if (bossShield <= 0) {
						bossShield = 0;
						bossShieldBreakTimer = 120;

						// シールド破壊演出を開始
						shieldBreakEffectTimer = kShieldBreakEffectMax;

						// 第1形態を倒したら、攻撃を止めて第2形態への切り替え演出を準備
						if (bossPhase == 1) {
							bossPhaseTransitionActive = 1;
							bossPhaseTransitionTimer = 0;
							bossPhaseTransitionCounter = 0;
							bossPhaseTransitionInterval = 24;
							bossTransitionVisualPhase = 1;
							bossTransitionDirection = (bossSpeedX >= 0.0f) ? 1.0f : -1.0f;
						}

						// スローモーション開始
						gameSpeed = 0.3f;
						slowMotionTimer = kSlowMotionMax;

						// 第3形態が倒されたら、倒した演出を始める
						if (bossPhase == 3 && bossDeathTimer == 0) {
							bossDeathTimer = 1;
							bossDeathSlowCounter = 0.0f;
						}
					}
				}

				allyBullets[allyBulletUpdateIndex].isExist = 0;
				screenShakeTimer = 2;

				for (int allySparkCount = 0; allySparkCount < 6; allySparkCount++) {

					for (int allySparkIndex = 0; allySparkIndex < kMaxSparks; allySparkIndex++) {

						if (!sparks[allySparkIndex].isExist) {

							sparks[allySparkIndex].x = allyBullets[allyBulletUpdateIndex].x;
							sparks[allySparkIndex].y = allyBullets[allyBulletUpdateIndex].y;
							sparks[allySparkIndex].velocityX = static_cast<float>(rand() % 100 - 50) / 10.0f;
							sparks[allySparkIndex].velocityY = static_cast<float>(rand() % 100 - 50) / 10.0f;
							sparks[allySparkIndex].life = 20;
							sparks[allySparkIndex].isExist = 1;

							break;
						}
					}
				}
			}
			// 画面外に出たら消す
			else if (allyBullets[allyBulletUpdateIndex].x < -50 || allyBullets[allyBulletUpdateIndex].x > 1970 ||
				allyBullets[allyBulletUpdateIndex].y < -50 || allyBullets[allyBulletUpdateIndex].y > 1230) {

				allyBullets[allyBulletUpdateIndex].isExist = 0;
			}
		}

		// 残像の更新処理
		for (int afterUpdateIndex = 0; afterUpdateIndex < kMaxAfterImages; afterUpdateIndex++) {

			if (afterImages[afterUpdateIndex].isExist) {

				// 残像の寿命を減らす
				afterImages[afterUpdateIndex].life--;

				if (afterImages[afterUpdateIndex].life <= 0) {
					afterImages[afterUpdateIndex].isExist = 0;
				}
			}
		}

		// ひし形砲台の先端は、攻撃が始まるまで毎フレームずっとボスのほうを向き続ける
		// （4回目のダッシュで攻撃が始まるので、その瞬間の向きで固定される）
		if (!isAttacking) {
			for (int diamondAngleIndex = 0;
				diamondAngleIndex < kMaxBoxes;
				diamondAngleIndex++) {

				if (diamonds[diamondAngleIndex].isExist) {

					float dx = bossX - diamonds[diamondAngleIndex].x;
					float dy = bossY - diamonds[diamondAngleIndex].y;

					diamonds[diamondAngleIndex].angle = atan2f(dy, dx);
				}
			}
		}

		// --- 無敵時間とスタミナの更新 ---
		if (playerInvincibleTimer > 0) {
			playerInvincibleTimer--;
		}

		if (staminaFlashTimer > 0) {
			staminaFlashTimer--;
		}

		// ダッシュしてから少し待つと、スタミナが回復していく
		if (staminaRegenTimer > 0) {
			staminaRegenTimer -= isBlueEyeOpen ? 2 : 1;   // 青目の間は回復が始まるのも早い
		}
		else if (stamina < kStaminaMax) {

			stamina += kStaminaRegen * (isBlueEyeOpen ? kBlueEyeStaminaRate : 1.0f);

			if (stamina > kStaminaMax) {
				stamina = kStaminaMax;
			}
		}

		// 10秒に1回、体力が回復する（体力が減っている間だけ数える）
		if (playerHealFlashTimer > 0) {
			playerHealFlashTimer--;
		}

		if (!isPlayerDead && playerHp > 0 && playerHp < kPlayerMaxHp) {

			playerHealTimer++;

			if (playerHealTimer >= kPlayerHealIntervalFrames) {
				playerHealTimer = 0;
				playerHp += kPlayerHealAmount;

				if (playerHp > kPlayerMaxHp) {
					playerHp = kPlayerMaxHp;
				}

				playerHealFlashTimer = 30;
			}
		}
		else {
			playerHealTimer = 0;
		}

		// スタミナが足りないのにダッシュを押したら、ゲージを赤く点滅させる
		if ((Controller::IsPressed(kPadButton10) || (keys[DIK_SPACE] && !preKeys[DIK_SPACE])) &&
			!isAttacking && !isPlayerDead && stamina < kDashStaminaCost) {
			staminaFlashTimer = 24;
		}

		// --- ダッシュ実行 ---
		//　ダッシュボタンが押されたとき、ダッシュが最大回数より小さかった時
		if ((Controller::IsPressed(kPadButton10) ||
			(keys[DIK_SPACE] && !preKeys[DIK_SPACE])) &&
			dashCount < kMaxDashes)
		{


			//　ダッシュがクールダウン中ではない時かつ、攻撃中じゃないなら
			if (dashCooldown <= 0 && !isAttacking && !isPlayerDead && stamina >= kDashStaminaCost)
			{
				currentFrame = 0;
				isCurrentFrameCount = 1;

				float startX = playerX;
				float startY = playerY;

				float dashDirX = cosf(playerAngle);
				float dashDirY = sinf(playerAngle);

				dashStartX = startX;
				dashStartY = startY;

				dashTargetX = startX + dashDirX * dashDistance;
				dashTargetY = startY + dashDirY * dashDistance;

				if (dashTargetX < playerRadius) dashTargetX = playerRadius;
				if (dashTargetX > 1920.0f - playerRadius) dashTargetX = 1920.0f - playerRadius;
				if (dashTargetY < playerRadius) dashTargetY = playerRadius;
				if (dashTargetY > 1180.0f - playerRadius) dashTargetY = 1180.0f - playerRadius;

				dashMoveTimer = kDashMoveFrames;
				dashStunTimer = kDashStunMax;

				if (currentFrame <= 0)
				{
					currentFrame++;
				}

				// プレイヤーの残像を発生させる
				for (int afterDashIndex = 0; afterDashIndex < kMaxPlayerAfterImages; afterDashIndex++) {

					float ratio = (float)afterDashIndex / (kMaxPlayerAfterImages - 1);

					afterImages[afterDashIndex].x = dashStartX + (dashTargetX - dashStartX) * ratio;
					afterImages[afterDashIndex].y = dashStartY + (dashTargetY - dashStartY) * ratio;

					afterImages[afterDashIndex].startX = afterImages[afterDashIndex].x;
					afterImages[afterDashIndex].startY = afterImages[afterDashIndex].y;

					afterImages[afterDashIndex].life = kAfterImageLife;
					afterImages[afterDashIndex].isExist = 1;
				}

				// メイン砲台
				if (boxCount < kMaxBoxes) {
					boxes[boxCount].x = startX;
					boxes[boxCount].y = startY;
					boxes[boxCount].width = 12;
					boxes[boxCount].height = 28;
					boxes[boxCount].color = 0x88FFFFFF;
					boxes[boxCount].delay = 0;

					// ひし形砲台の生成
					diamonds[boxCount].x = startX;
					diamonds[boxCount].y = startY;

					float dx = bossX - startX;
					float dy = bossY - startY;

					diamonds[boxCount].angle = atan2f(dy, dx);
					diamonds[boxCount].openSize = 0.0f;
					diamonds[boxCount].isExist = 1;

					boxes[boxCount].isExist = 1;
					boxCount++;
				}

				for (int p = 0; p < 3; p++) {
					if (boxCount < kMaxBoxes) {

						float ratio = (float)(p + 1) / 4.0f;

						boxes[boxCount].x = startX + (dashTargetX - startX) * ratio;
						boxes[boxCount].y = startY + (dashTargetY - startY) * ratio;
						boxes[boxCount].width = 12;
						boxes[boxCount].height = 28;
						boxes[boxCount].color = 0x88FFFFFF;
						boxes[boxCount].delay = (p + 1) * 3;

						diamonds[boxCount].x = boxes[boxCount].x;
						diamonds[boxCount].y = boxes[boxCount].y;

						float dx = bossX - boxes[boxCount].x;
						float dy = bossY - boxes[boxCount].y;

						diamonds[boxCount].angle = atan2f(dy, dx);
						diamonds[boxCount].openSize = 0.0f;
						diamonds[boxCount].isExist = 1;

						boxes[boxCount].isExist = 1;
						boxCount++;
					}
				}

				// 軌道線
				if (lineCount < kMaxLines) {
					lines[lineCount].startX = startX;
					lines[lineCount].startY = startY;
					lines[lineCount].endX = dashTargetX;
					lines[lineCount].endY = dashTargetY;
					lines[lineCount].isExist = 1;
					lineCount++;
				}

				dashCount++;
				dashCooldown = kDashCooldownMax;

				// スタミナを使う
				stamina -= kDashStaminaCost;
				staminaRegenTimer = kStaminaRegenDelay;

				if (dashCount == kMaxDashes) {
					isAttacking = true;
					currentAttackIndex = 0;
					attackTimer = 10;

					// 弾モードで4本の軌道線が「四角」になったら、仲間を召喚する（呼んだ仲間は、極太レーザーを撃つまで残る）
					{
						float squareCenterX = 0.0f;
						float squareCenterY = 0.0f;

						if (attackType == 1 && detectSquareDash(squareCenterX, squareCenterY)) {

							int squareSpawned = 0;
							const int squareFirstLine = lineCount - 4;
							(void)squareFirstLine;   // 角から出すのをやめたので使っていない（警告よけ）

							for (int squareSpawnIndex = 0; squareSpawnIndex < kMaxStageEnemies && squareSpawned < kSquareAllyCount; squareSpawnIndex++) {

								// すでに仲間になっている枠は使わない
								if (stageEnemies[squareSpawnIndex].isAlly) {
									continue;
								}

								// 四角の4つの角から順番に出す（出たあとは、プレイヤーの後ろの群れに飛んでいく）
								int squareCorner = squareSpawned % 4;

								(void)squareCorner;   // 角から出すのをやめたので使っていない（警告よけ）

								// 四角の真ん中から出す
								float squareCornerX = squareCenterX;
								float squareCornerY = squareCenterY;

								stageEnemies[squareSpawnIndex].x = squareCornerX;
								stageEnemies[squareSpawnIndex].y = squareCornerY;
								stageEnemies[squareSpawnIndex].velocityX = 0.0f;
								stageEnemies[squareSpawnIndex].velocityY = 0.0f;
								stageEnemies[squareSpawnIndex].wanderTimer = 0;
								stageEnemies[squareSpawnIndex].flash = 0;
								stageEnemies[squareSpawnIndex].shootTimer = 20 + rand() % 60;
								stageEnemies[squareSpawnIndex].isAlly = 1;
								stageEnemies[squareSpawnIndex].isSummonedAlly = 1;
								stageEnemies[squareSpawnIndex].isExist = 1;

								// 召喚の魔法陣（四角の真ん中に1つ出す）
								for (int magicSpawnIndex = 0; squareSpawned == 0 && magicSpawnIndex < kMaxMagicCircles; magicSpawnIndex++) {

									if (!magicCircles[magicSpawnIndex].isExist) {

										magicCircles[magicSpawnIndex].x = squareCornerX;
										magicCircles[magicSpawnIndex].y = squareCornerY;
										magicCircles[magicSpawnIndex].life = kMagicCircleFrames;
										magicCircles[magicSpawnIndex].isExist = 1;

										break;
									}
								}

								// 召喚の火花
								for (int squareSparkCount = 0; squareSparkCount < 8; squareSparkCount++) {

									for (int squareSparkIndex = 0; squareSparkIndex < kMaxSparks; squareSparkIndex++) {

										if (!sparks[squareSparkIndex].isExist) {

											sparks[squareSparkIndex].x = squareCornerX;
											sparks[squareSparkIndex].y = squareCornerY;
											sparks[squareSparkIndex].velocityX = static_cast<float>(rand() % 100 - 50) / 10.0f;
											sparks[squareSparkIndex].velocityY = static_cast<float>(rand() % 100 - 50) / 10.0f;
											sparks[squareSparkIndex].life = 30;
											sparks[squareSparkIndex].isExist = 1;

											break;
										}
									}
								}

								squareSpawned++;
							}
						}
					}

					// レーザーモードで四角を作っていたら、普通の発射ではなく溜め技にする
					// 四角で呼んだ仲間が10体いて、四角を作っていたら、仲間を使って極太レーザーを撃つ
					if (attackType == 2 && countSummonedAllies() >= kMegaLaserAllyCost && detectSquareDash(megaLaserX, megaLaserY)) {

						consumeSummonedAllies(kMegaLaserAllyCost);

						megaLaserState = 1;
						megaLaserTimer = 0;
						tameVoice = Novice::PlayAudio(tame, 0, 0.5f);
						megaLaserAngle = atan2f(bossY - megaLaserY, bossX - megaLaserX);

						// 砲台（ひし形・小さな長方形）は出さない
						for (int megaHideIndex = 0; megaHideIndex < kMaxBoxes; megaHideIndex++) {
							boxes[megaHideIndex].isExist = 0;
							diamonds[megaHideIndex].isExist = 0;
						}
					}
				}
			}

		}

		// 小長方形の表示ディレイ
		for (int delayIndex = 0; delayIndex < boxCount; delayIndex++) {
			if (boxes[delayIndex].isExist && boxes[delayIndex].delay > 0) {
				boxes[delayIndex].delay--;
			}
		}

		// ひし形が開く処理
		for (int diamondUpdateIndex = 0;
			diamondUpdateIndex < kMaxBoxes;
			diamondUpdateIndex++) {

			if (diamonds[diamondUpdateIndex].isExist) {

				if (isAttacking) {

					diamonds[diamondUpdateIndex].openSize += 3.0f;

					if (diamonds[diamondUpdateIndex].openSize > 25.0f) {
						diamonds[diamondUpdateIndex].openSize = 25.0f;
					}
				}
			}
		}

		// --- 仲間が粒になって集まる動き ---
		for (int megaGatherUpdateIndex = 0; megaGatherUpdateIndex < kMaxMegaGather; megaGatherUpdateIndex++) {

			if (!megaGather[megaGatherUpdateIndex].isExist) {
				continue;
			}

			megaGather[megaGatherUpdateIndex].timer++;

			if (megaGather[megaGatherUpdateIndex].timer >= megaGather[megaGatherUpdateIndex].duration) {
				megaGather[megaGatherUpdateIndex].isExist = 0;
			}
		}

		// --- 仲間本体が集まる動き（着いたら消えて、小さな火花が散る） ---
		for (int megaGatherAllyUpdateIndex = 0; megaGatherAllyUpdateIndex < kMaxMegaGatherAllies; megaGatherAllyUpdateIndex++) {

			if (!megaGatherAllies[megaGatherAllyUpdateIndex].isExist) {
				continue;
			}

			megaGatherAllies[megaGatherAllyUpdateIndex].timer++;

			if (megaGatherAllies[megaGatherAllyUpdateIndex].timer >= megaGatherAllies[megaGatherAllyUpdateIndex].duration) {

				megaGatherAllies[megaGatherAllyUpdateIndex].isExist = 0;

				for (int arriveSparkCount = 0; arriveSparkCount < 3; arriveSparkCount++) {

					for (int arriveSparkIndex = 0; arriveSparkIndex < kMaxSparks; arriveSparkIndex++) {

						if (!sparks[arriveSparkIndex].isExist) {

							sparks[arriveSparkIndex].x = megaLaserX;
							sparks[arriveSparkIndex].y = megaLaserY;
							sparks[arriveSparkIndex].velocityX = static_cast<float>(rand() % 100 - 50) / 10.0f;
							sparks[arriveSparkIndex].velocityY = static_cast<float>(rand() % 100 - 50) / 10.0f;
							sparks[arriveSparkIndex].life = 20;
							sparks[arriveSparkIndex].isExist = 1;

							break;
						}
					}
				}
			}
		}

		// --- 溜め技（超極太レーザー）の処理 ---
		if (megaLaserState != 0) {

			megaLaserTimer++;

			// コントローラーの振動（溜めている間は少しずつ強く、発射している間は強く振動し続ける）
			if (megaLaserState == 1) {
				if (megaLaserTimer < kMegaChargeFrames / 2) {
					Controller::SetVibration(12000, 12000);
				}
				else {
					Controller::SetVibration(30000, 30000);
				}
			}
			else {
				Controller::SetVibration(60000, 60000);
			}

			// 振動は2フレームごとに更新される（レーザーが終わると自然に止まる）
			vibrationTimer = 2;

			// ボスのほうを向き続ける
			megaLaserAngle = atan2f(bossY - megaLaserY, bossX - megaLaserX);

			if (megaLaserState == 1) {

				// 溜めの終わりが近づくと画面が小さく揺れる
				if (megaLaserTimer > kMegaChargeFrames - 40 && megaLaserTimer % 6 == 0) {
					screenShakeTimer = 3;
				}

				// 溜まったら発射
				if (megaLaserTimer >= kMegaChargeFrames) {
					megaLaserState = 2;
					megaLaserTimer = 0;
					screenShakeTimer = 20;
					if (tameVoice != -1) { Novice::StopAudio(tameVoice); tameVoice = -1; }
					megaBeamVoice = Novice::PlayAudio(megaBeam, 0, 0.5f);
				}
			}
			else {

				// 出るときは8フレームで太くなり、消えるときは15フレームで細くなる
				float megaHitGrow = (float)megaLaserTimer / 8.0f;
				float megaHitFade = (float)(kMegaFireFrames - megaLaserTimer) / 15.0f;

				if (megaHitGrow > 1.0f) {
					megaHitGrow = 1.0f;
				}

				if (megaHitFade < megaHitGrow) {
					megaHitGrow = megaHitFade;
				}

				if (megaHitGrow < 0.0f) {
					megaHitGrow = 0.0f;
				}

				float megaDirX = cosf(megaLaserAngle);
				float megaDirY = sinf(megaLaserAngle);
				float megaToBossX = bossX - megaLaserX;
				float megaToBossY = bossY - megaLaserY;

				// レーザーの進行方向にどれだけ進んでいるか／横にどれだけ離れているか
				float megaAlong = megaToBossX * megaDirX + megaToBossY * megaDirY;
				float megaSide = -megaToBossX * megaDirY + megaToBossY * megaDirX;

				// バリアがあるときは、バリアの外側で当たる
				float megaBarrierPad = (bossBarrier > 0) ? kBossBarrierExtraRadius : 0.0f;
				float megaHitRange = kMegaLaserHalfWidth * megaHitGrow + bossRadius + megaBarrierPad;

				// 出ている間はずっと画面を揺らす
				screenShakeTimer = 3;

				// ボスに当たっている間、毎フレームシールドを減らす
				if (megaAlong >= 0.0f && megaAlong <= kMegaLaserLength + bossRadius && fabsf(megaSide) <= megaHitRange) {

					// バリアに当たっている間は、バリアが見えている
					if (bossBarrier > 0) {
						barrierHitTimer = kBarrierShowFrames;
					}

					damageBossShield(kMegaLaserDamage, 0, (megaLaserTimer % kMegaPopupInterval == 0) ? kMegaPopupValue : 0);   // レーザーはバリアを壊せない

					// 3フレームに1回、レーザーが当たっている場所から火花を出す
					if (megaLaserTimer % 3 == 0) {

						float megaHitX = bossX - megaDirX * (bossRadius + megaBarrierPad);
						float megaHitY = bossY - megaDirY * (bossRadius + megaBarrierPad);

						for (int megaSparkCount = 0; megaSparkCount < 8; megaSparkCount++) {

							for (int megaSparkIndex = 0; megaSparkIndex < kMaxSparks; megaSparkIndex++) {

								if (!sparks[megaSparkIndex].isExist) {

									sparks[megaSparkIndex].x = megaHitX;
									sparks[megaSparkIndex].y = megaHitY;

									sparks[megaSparkIndex].velocityX =
										static_cast<float>(rand() % 160 - 80) / 10.0f;

									sparks[megaSparkIndex].velocityY =
										static_cast<float>(rand() % 160 - 80) / 10.0f;

									sparks[megaSparkIndex].life = 40;
									sparks[megaSparkIndex].isExist = 1;
									break;
								}
							}
						}
					}
				}

				// 5秒たった、またはボスのシールドが壊れたら終わり（普通の攻撃の終わりと同じ後片付け）
				if (megaLaserTimer >= kMegaFireFrames || bossShield <= 0 || shieldBreakEffectTimer > 0) {

					if (megaBeamVoice != -1) { Novice::StopAudio(megaBeamVoice); megaBeamVoice = -1; }
					megaLaserState = 0;
					megaLaserTimer = 0;

					for (int megaClearIndex = 0; megaClearIndex < kMaxBoxes; megaClearIndex++) {
						diamonds[megaClearIndex].isExist = 0;
					}

					dashCount = 0;
					boxCount = 0;
					isAttacking = 0;

					for (int megaClearLineIndex = 0; megaClearLineIndex < kMaxLines; megaClearLineIndex++) {
						lines[megaClearLineIndex].isExist = 0;
					}

					lineCount = 0;
				}
			}
		}

		// --- 連続照射処理 ---
		if (isAttacking && megaLaserState == 0) {

			if (attackTimer > 0) {
				attackTimer--;
			}
			else {

				if (currentAttackIndex < boxCount) {

					if (boxes[currentAttackIndex].isExist) {

						float startX = boxes[currentAttackIndex].x;
						float startY = boxes[currentAttackIndex].y;

						// ひし形の先端が向いている方向を取得
						float directionX = cosf(diamonds[currentAttackIndex].angle);
						float directionY = sinf(diamonds[currentAttackIndex].angle);

						if (attackType == 1) {

							beams[currentAttackIndex].velocityX = directionX;
							beams[currentAttackIndex].velocityY = directionY;

							beams[currentAttackIndex].x = startX;
							beams[currentAttackIndex].y = startY;

							beams[currentAttackIndex].speed = 0.5f;
							beams[currentAttackIndex].isShot = 1;

							for (int trailInitIndex = 0; trailInitIndex < 8; trailInitIndex++) {
								beams[currentAttackIndex].trailX[trailInitIndex] = startX;
								beams[currentAttackIndex].trailY[trailInitIndex] = startY;
							}
						}
						else if (attackType == 2) {

							lasers[currentAttackIndex].x = startX;
							lasers[currentAttackIndex].y = startY;

							lasers[currentAttackIndex].velocityX = directionX;
							lasers[currentAttackIndex].velocityY = directionY;

							lasers[currentAttackIndex].length = 0.0f;
							lasers[currentAttackIndex].maxLength = 2000.0f;
							lasers[currentAttackIndex].timer = 100;
							lasers[currentAttackIndex].isShot = 1;
							lasers[currentAttackIndex].sparkMade = 0;
							lasers[currentAttackIndex].shakeMade = 0;
						}

						boxes[currentAttackIndex].isExist = 0;
					}

					currentAttackIndex++;
					attackTimer = 2;
				}
				else {

					for (int diamondClearIndex = 0;
						diamondClearIndex < kMaxBoxes;
						diamondClearIndex++) {

						diamonds[diamondClearIndex].isExist = 0;
					}
					dashCount = 0;
					boxCount = 0;
					isAttacking = 0;

					for (int clearLineIndex = 0; clearLineIndex < kMaxLines; clearLineIndex++) {
						lines[clearLineIndex].isExist = 0;
					}

					lineCount = 0;
				}
			}
		}

		// ダメージの数字の更新（ふわっと上にのぼって消える）
		for (int popupUpdateIndex = 0; popupUpdateIndex < kMaxDamagePopups; popupUpdateIndex++) {

			if (damagePopups[popupUpdateIndex].isExist) {

				damagePopups[popupUpdateIndex].y -= 1.2f;
				damagePopups[popupUpdateIndex].life--;

				if (damagePopups[popupUpdateIndex].life <= 0) {
					damagePopups[popupUpdateIndex].isExist = 0;
				}
			}
		}

		// 魔法陣の更新
		for (int magicUpdateIndex = 0; magicUpdateIndex < kMaxMagicCircles; magicUpdateIndex++) {

			if (magicCircles[magicUpdateIndex].isExist) {

				magicCircles[magicUpdateIndex].life--;

				if (magicCircles[magicUpdateIndex].life <= 0) {
					magicCircles[magicUpdateIndex].isExist = 0;
				}
			}
		}

		// 火花パーティクル更新
		for (int sparkUpdateIndex = 0; sparkUpdateIndex < kMaxSparks; sparkUpdateIndex++) {

			if (sparks[sparkUpdateIndex].isExist) {

				sparks[sparkUpdateIndex].x += sparks[sparkUpdateIndex].velocityX;
				sparks[sparkUpdateIndex].y += sparks[sparkUpdateIndex].velocityY;

				sparks[sparkUpdateIndex].velocityX *= 0.94f;
				sparks[sparkUpdateIndex].velocityY *= 0.94f;

				sparks[sparkUpdateIndex].life--;

				if (sparks[sparkUpdateIndex].life <= 0) {
					sparks[sparkUpdateIndex].isExist = 0;
				}
			}
		}

		// 放射状ヒットエフェクトの更新
		for (int hitBurstUpdateIndex = 0;
			hitBurstUpdateIndex < kMaxHitBursts;
			hitBurstUpdateIndex++) {

			if (hitBursts[hitBurstUpdateIndex].isExist) {

				hitBursts[hitBurstUpdateIndex].radius += 14.0f;
				hitBursts[hitBurstUpdateIndex].life--;

				if (hitBursts[hitBurstUpdateIndex].life <= 0) {
					hitBursts[hitBurstUpdateIndex].isExist = 0;
				}
			}
		}

		if (bombSoundCooldown > 0) { bombSoundCooldown--; }

		// 爆弾の更新
		for (int bombUpdateIndex = 0; bombUpdateIndex < kMaxBombs; bombUpdateIndex++) {

			if (bombs[bombUpdateIndex].isExist) {

				if (!bombs[bombUpdateIndex].exploded) {
					// 爆弾を移動させる
					if (bombs[bombUpdateIndex].isFalling) {

						bombs[bombUpdateIndex].x += bombs[bombUpdateIndex].velocityX;
						bombs[bombUpdateIndex].y += bombs[bombUpdateIndex].velocityY;

						// 少しずつ下に落ちる
						bombs[bombUpdateIndex].velocityY += 0.12f;
					}

					bombs[bombUpdateIndex].timer--;

					if (bombs[bombUpdateIndex].timer <= 0) {

						bombs[bombUpdateIndex].exploded = 1;

						// 爆弾の爆発音（突進で落とした爆弾も、召喚された敵の爆発も同じ音。グリッチ爆弾は鳴らさない）
						if (!bombs[bombUpdateIndex].isGlitch && bombSoundCooldown <= 0) {
							Novice::PlayAudio(bombBlastSound, 0, 0.5f);
							bombSoundCooldown = 6;
						}

						// 爆発に巻き込まれたらダメージ
						{
							float bombHitRadius = bombs[bombUpdateIndex].isGlitch ? kGlitchBombExplosionRadius : kBombExplosionRadius;
							float bombHitDx = playerX - bombs[bombUpdateIndex].x;
							float bombHitDy = playerY - bombs[bombUpdateIndex].y;

							if (sqrtf(bombHitDx * bombHitDx + bombHitDy * bombHitDy) <= bombHitRadius + playerRadius) {
								damagePlayer(1);
							}
						}

						if (bombs[bombUpdateIndex].isGlitch) {
							bombs[bombUpdateIndex].life = 12;
							screenShakeTimer = 4;

							// グリッチパーティクルを発生
							for (int p = 0; p < 50; p++) {

								for (int glitchSpawnIndex = 0;
									glitchSpawnIndex < kMaxGlitchParticles;
									glitchSpawnIndex++) {

									if (!glitchParticles[glitchSpawnIndex].isExist) {

										float angle = (float)(rand() % 628) / 100.0f;
										float particleSpeed = 2.0f + (float)(rand() % 90) / 10.0f;

										glitchParticles[glitchSpawnIndex].x = bombs[bombUpdateIndex].x;
										glitchParticles[glitchSpawnIndex].y = bombs[bombUpdateIndex].y;
										glitchParticles[glitchSpawnIndex].velocityX = cosf(angle) * particleSpeed;
										glitchParticles[glitchSpawnIndex].velocityY = sinf(angle) * particleSpeed;
										glitchParticles[glitchSpawnIndex].width = 7 + rand() % 14;
										glitchParticles[glitchSpawnIndex].height = 5 + rand() % 9;
										glitchParticles[glitchSpawnIndex].life = 8 + rand() % 9;

										int colorType = rand() % 4;
										if (colorType == 0) {
											glitchParticles[glitchSpawnIndex].color = 0xFF2255FF;
										}
										else if (colorType == 1) {
											glitchParticles[glitchSpawnIndex].color = 0xAA22FFFF;
										}
										else if (colorType == 2) {
											glitchParticles[glitchSpawnIndex].color = 0x00FFFFFF;
										}
										else {
											glitchParticles[glitchSpawnIndex].color = WHITE;
										}

										glitchParticles[glitchSpawnIndex].isExist = 1;
										break;
									}
								}
							}
						}
						else {
							bombs[bombUpdateIndex].life = 25;
							screenShakeTimer = 12;
						}
					}
				}
				else {

					bombs[bombUpdateIndex].life--;

					if (bombs[bombUpdateIndex].life <= 0) {
						bombs[bombUpdateIndex].isExist = 0;
					}
				}
			}
		}

		// グリッチパーティクルの更新
		for (int glitchUpdateIndex = 0;
			glitchUpdateIndex < kMaxGlitchParticles;
			glitchUpdateIndex++) {

			if (glitchParticles[glitchUpdateIndex].isExist) {

				glitchParticles[glitchUpdateIndex].x += glitchParticles[glitchUpdateIndex].velocityX;
				glitchParticles[glitchUpdateIndex].y += glitchParticles[glitchUpdateIndex].velocityY;

				glitchParticles[glitchUpdateIndex].velocityX *= 0.88f;
				glitchParticles[glitchUpdateIndex].velocityY *= 0.88f;

				glitchParticles[glitchUpdateIndex].life--;

				if (glitchParticles[glitchUpdateIndex].life <= 0) {
					glitchParticles[glitchUpdateIndex].isExist = 0;
				}
			}
		}

		// ボス爆発エフェクトの更新
		for (int explosionUpdateIndex = 0;
			explosionUpdateIndex < kMaxBossExplosions;
			explosionUpdateIndex++) {

			if (bossExplosions[explosionUpdateIndex].isExist) {

				// 爆発を大きくする
				bossExplosions[explosionUpdateIndex].radius += 7.0f;

				// 寿命を減らす
				bossExplosions[explosionUpdateIndex].life--;

				// 寿命がなくなったら消す
				if (bossExplosions[explosionUpdateIndex].life <= 0) {
					bossExplosions[explosionUpdateIndex].isExist = 0;
				}
			}
		}

		// ボス爆発パーティクルの更新
		for (int particleUpdateIndex = 0;
			particleUpdateIndex < kMaxBossExplosionParticles;
			particleUpdateIndex++) {

			if (bossExplosionParticles[particleUpdateIndex].isExist) {

				bossExplosionParticles[particleUpdateIndex].x +=
					bossExplosionParticles[particleUpdateIndex].velocityX;

				bossExplosionParticles[particleUpdateIndex].y +=
					bossExplosionParticles[particleUpdateIndex].velocityY;

				bossExplosionParticles[particleUpdateIndex].velocityX *= 0.94f;
				bossExplosionParticles[particleUpdateIndex].velocityY *= 0.94f;

				bossExplosionParticles[particleUpdateIndex].radius *= 0.94f;

				bossExplosionParticles[particleUpdateIndex].life--;

				if (bossExplosionParticles[particleUpdateIndex].life <= 0) {
					bossExplosionParticles[particleUpdateIndex].isExist = 0;
				}
			}
		}

		// 弾の移動・加速処理
		for (int beamUpdateIndex = 0; beamUpdateIndex < kMaxBoxes; beamUpdateIndex++) {

			if (beams[beamUpdateIndex].isShot) {

				for (int trailMoveIndex = 7; trailMoveIndex > 0; trailMoveIndex--) {
					beams[beamUpdateIndex].trailX[trailMoveIndex] = beams[beamUpdateIndex].trailX[trailMoveIndex - 1];
					beams[beamUpdateIndex].trailY[trailMoveIndex] = beams[beamUpdateIndex].trailY[trailMoveIndex - 1];
				}

				beams[beamUpdateIndex].trailX[0] = beams[beamUpdateIndex].x;
				beams[beamUpdateIndex].trailY[0] = beams[beamUpdateIndex].y;

				beams[beamUpdateIndex].speed += 0.1f + beams[beamUpdateIndex].speed * 0.2f;

				if (beams[beamUpdateIndex].speed > 35.0f) {
					beams[beamUpdateIndex].speed = 35.0f;
				}

				// 青目の間は弾が速くなる
				float blueEyeBeamRate = isBlueEyeOpen ? kBlueEyeShotRate : 1.0f;

				// 弾はボスを追いかける（ボスが動いても絶対に当たる）
				{
					float homingDx = bossX - beams[beamUpdateIndex].x;
					float homingDy = bossY - beams[beamUpdateIndex].y;
					float homingLength = sqrtf(homingDx * homingDx + homingDy * homingDy);

					if (homingLength > 0.001f) {

						// いまの向きに、ボスの向きを混ぜて、長さを1にそろえる
						float homingVx = beams[beamUpdateIndex].velocityX * (1.0f - kBeamHomingRate) + homingDx / homingLength * kBeamHomingRate;
						float homingVy = beams[beamUpdateIndex].velocityY * (1.0f - kBeamHomingRate) + homingDy / homingLength * kBeamHomingRate;
						float homingVLength = sqrtf(homingVx * homingVx + homingVy * homingVy);

						if (homingVLength > 0.001f) {
							beams[beamUpdateIndex].velocityX = homingVx / homingVLength;
							beams[beamUpdateIndex].velocityY = homingVy / homingVLength;
						}
						else {
							beams[beamUpdateIndex].velocityX = homingDx / homingLength;
							beams[beamUpdateIndex].velocityY = homingDy / homingLength;
						}
					}
				}

				beams[beamUpdateIndex].x += beams[beamUpdateIndex].velocityX * beams[beamUpdateIndex].speed * blueEyeBeamRate;
				beams[beamUpdateIndex].y += beams[beamUpdateIndex].velocityY * beams[beamUpdateIndex].speed * blueEyeBeamRate;

				float dx = bossX - beams[beamUpdateIndex].x;
				float dy = bossY - beams[beamUpdateIndex].y;

				// バリアがあるときは、バリアの外側で当たる
				float beamBarrierPad = (bossBarrier > 0) ? kBossBarrierExtraRadius : 0.0f;

				// ボスに弾が当たったら
				if (dx * dx + dy * dy <
					(bossRadius + 10.0f + beamBarrierPad) * (bossRadius + 10.0f + beamBarrierPad)) {

					beams[beamUpdateIndex].isShot = 0;

					// ボスのシールドを減らす
					// バリアに当たったら、バリアが見えるようになる（当たった向きが光る）
					if (bossBarrier > 0) {
						barrierHitTimer = kBarrierShowFrames;
					}

					damageBossShield(kBeamDamage, 1, kBeamPopupValue);   // プレイヤーの弾はバリアを壊せる

					screenShakeTimer = 8;
					Controller::SetVibration(60000, 60000);
					vibrationTimer = 3;

					// 弾が当たった場所（弾からボスの中心への線が、ボスの表面と交わるところ）
					float beamHitDistance = sqrtf(dx * dx + dy * dy);
					float beamHitRadius = bossRadius + beamBarrierPad;
					float beamHitX = beams[beamUpdateIndex].x;
					float beamHitY = beams[beamUpdateIndex].y;

					if (beamHitDistance > 0.001f) {
						beamHitX = bossX - dx / beamHitDistance * beamHitRadius;
						beamHitY = bossY - dy / beamHitDistance * beamHitRadius;
					}

					// 弾が当たった場所から火花を発生
					for (int p = 0; p < 25; p++) {

						for (int sparkSpawnIndex = 0; sparkSpawnIndex < kMaxSparks; sparkSpawnIndex++) {

							if (!sparks[sparkSpawnIndex].isExist) {



								sparks[sparkSpawnIndex].x = beamHitX;
								sparks[sparkSpawnIndex].y = beamHitY;

								// X・Y方向の速度をランダムに設定
								sparks[sparkSpawnIndex].velocityX =
									static_cast<float>(rand() % 160 - 80) / 10.0f;

								sparks[sparkSpawnIndex].velocityY =
									static_cast<float>(rand() % 160 - 80) / 10.0f;

								sparks[sparkSpawnIndex].life = 40;
								sparks[sparkSpawnIndex].isExist = 1;

								break;
							}
						}
					}
				}

				if (beams[beamUpdateIndex].x < -50 || beams[beamUpdateIndex].x > 1970 ||
					beams[beamUpdateIndex].y < -50 || beams[beamUpdateIndex].y > 1230) {
					beams[beamUpdateIndex].isShot = 0;
				}
			}
		}

		// レーザーの伸びる処理
		for (int laserUpdateIndex = 0; laserUpdateIndex < kMaxBoxes; laserUpdateIndex++) {

			if (lasers[laserUpdateIndex].isShot) {

				if (lasers[laserUpdateIndex].length < lasers[laserUpdateIndex].maxLength) {

					lasers[laserUpdateIndex].length += 60.0f * (isBlueEyeOpen ? kBlueEyeShotRate : 1.0f);

					if (lasers[laserUpdateIndex].length > lasers[laserUpdateIndex].maxLength) {
						lasers[laserUpdateIndex].length = lasers[laserUpdateIndex].maxLength;
					}
				}
				else {

					lasers[laserUpdateIndex].timer++;

					if (lasers[laserUpdateIndex].timer >= 30) {
						lasers[laserUpdateIndex].isShot = 0;
					}
				}

				// レーザーがボスに当たったか判定
				float dx = bossX - lasers[laserUpdateIndex].x;
				float dy = bossY - lasers[laserUpdateIndex].y;

				// レーザーの進行方向にどれだけ進んでいるか
				float along =
					dx * lasers[laserUpdateIndex].velocityX +
					dy * lasers[laserUpdateIndex].velocityY;

				// レーザーの横方向にどれだけ離れているか
				float side =
					dx * (-lasers[laserUpdateIndex].velocityY) +
					dy * lasers[laserUpdateIndex].velocityX;

				// バリアがあるときは、バリアの外側で当たる
				float laserBarrierPad = (bossBarrier > 0) ? kBossBarrierExtraRadius : 0.0f;

				if (lasers[laserUpdateIndex].isShot &&
					along >= 0.0f &&
					along <= lasers[laserUpdateIndex].length + bossRadius + laserBarrierPad &&
					side * side <= (bossRadius + laserBarrierPad) * (bossRadius + laserBarrierPad) &&
					!lasers[laserUpdateIndex].sparkMade) {

					// バリアに当たったら、バリアが見えるようになる
					if (bossBarrier > 0) {
						barrierHitTimer = kBarrierShowFrames;
					}

					// ボスのシールドを減らす
					damageBossShield(kLaserDamage, 0, kLaserPopupValue);   // レーザーはバリアを壊せない

					screenShakeTimer = 8;
					Controller::SetVibration(60000, 60000);
					vibrationTimer = 3;

					// 放射状ヒットエフェクトを発生
					for (int hitBurstSpawnIndex = 0;
						hitBurstSpawnIndex < kMaxHitBursts;
						hitBurstSpawnIndex++) {

						if (!hitBursts[hitBurstSpawnIndex].isExist) {

							hitBursts[hitBurstSpawnIndex].x = bossX;
							hitBursts[hitBurstSpawnIndex].y = bossY;
							hitBursts[hitBurstSpawnIndex].radius = 5.0f;
							hitBursts[hitBurstSpawnIndex].life = 8;
							hitBursts[hitBurstSpawnIndex].isExist = 1;

							break;
						}
					}

					// 火花パーティクルを発生
					for (int p = 0; p < 25; p++) {

						for (int laserSparkIndex = 0;
							laserSparkIndex < kMaxSparks;
							laserSparkIndex++) {

							if (!sparks[laserSparkIndex].isExist) {

								sparks[laserSparkIndex].x = bossX;
								sparks[laserSparkIndex].y = bossY;

								sparks[laserSparkIndex].velocityX =
									static_cast<float>(rand() % 160 - 80) / 10.0f;

								sparks[laserSparkIndex].velocityY =
									static_cast<float>(rand() % 160 - 80) / 10.0f;

								sparks[laserSparkIndex].life = 40;
								sparks[laserSparkIndex].isExist = 1;
								break;
							}
						}
					}

					lasers[laserUpdateIndex].sparkMade = 1;
					lasers[laserUpdateIndex].shakeMade = 1;
				}
			}
		}

		// 画面外制限
		if (playerX - playerRadius < 0.0f) playerX = playerRadius;
		if (playerX + playerRadius > 1920.0f) playerX = 1920.0f - playerRadius;
		if (playerY - playerRadius < 0.0f) playerY = playerRadius;
		if (playerY + playerRadius > 1180.0f) playerY = 1180.0f - playerRadius;

		///
		/// ↑更新処理ここまで
		///

		///
		/// ↓描画処理ここから
		///

		// 背景
		drawBossBackground();

		// ダッシュ軌道線
		for (int lineDrawIndex = 0; lineDrawIndex < lineCount; lineDrawIndex++) {

			if (lines[lineDrawIndex].isExist) {

				Novice::DrawLine(
					(int)lines[lineDrawIndex].startX,
					(int)lines[lineDrawIndex].startY,
					(int)lines[lineDrawIndex].endX,
					(int)lines[lineDrawIndex].endY,
					0x00FFFFFF
				);
			}
		}

		// 召喚の魔法陣の描画
		drawMagicCircles();

		// ひし形砲台の描画
		for (int diamondDrawIndex = 0;
			diamondDrawIndex < kMaxBoxes;
			diamondDrawIndex++) {

			if (diamonds[diamondDrawIndex].isExist &&
				boxes[diamondDrawIndex].isExist &&
				boxes[diamondDrawIndex].delay == 0) {

				float x = diamonds[diamondDrawIndex].x;
				float y = diamonds[diamondDrawIndex].y;
				float angle = diamonds[diamondDrawIndex].angle;
				float open = diamonds[diamondDrawIndex].openSize;

				float frontX = cosf(angle);
				float frontY = sinf(angle);

				float sideX = -sinf(angle);
				float sideY = cosf(angle);

				float size = 20.0f;

				// 先端
				int tipX = (int)(x + frontX * size);
				int tipY = (int)(y + frontY * size);

				// 上側
				int topX = (int)(x + sideX * (size - open));
				int topY = (int)(y + sideY * (size - open));

				// 下側
				int bottomX = (int)(x - sideX * (size - open));
				int bottomY = (int)(y - sideY * (size - open));

				// 後ろ
				int backX = (int)(x - frontX * size);
				int backY = (int)(y - frontY * size);

				// 上側の三角形
				Novice::DrawTriangle(
					tipX, tipY,
					topX, topY,
					backX, backY,
					boxes[diamondDrawIndex].color,
					kFillModeSolid
				);

				// 下側の三角形
				Novice::DrawTriangle(
					tipX, tipY,
					backX, backY,
					bottomX, bottomY,
					boxes[diamondDrawIndex].color,
					kFillModeSolid
				);
			}
		}

		// 丸い弾の描画
		for (int beamDrawIndex = 0; beamDrawIndex < kMaxBoxes; beamDrawIndex++) {

			if (beams[beamDrawIndex].isShot) {

				for (int trailDrawIndex = 7; trailDrawIndex >= 0; trailDrawIndex--) {

					int size = 3 + (7 - trailDrawIndex);

					// 円の直径に合わせてぼかしのサイズを決める
					float blurScale = (size * 2.0f) / 700.0f;

					Novice::DrawSprite(
						(int)(beams[beamDrawIndex].trailX[trailDrawIndex] - size),
						(int)(beams[beamDrawIndex].trailY[trailDrawIndex] - size),
						bokasiTexture,
						blurScale,
						blurScale,
						0.0f,
						0x33FFFFFF
					);

					// 残像本体
					Novice::DrawEllipse(
						(int)beams[beamDrawIndex].trailX[trailDrawIndex],
						(int)beams[beamDrawIndex].trailY[trailDrawIndex],
						size,
						size,
						0.0f,
						0x00FFFFFF,
						kFillModeSolid
					);

				}

				// 弾のぼかし
				Novice::DrawSprite(
					(int)(beams[beamDrawIndex].x - 21.0f),
					(int)(beams[beamDrawIndex].y - 21.0f),
					bokasiTexture,
					0.06f,
					0.06f,
					0.0f,
					0x33FFFFFF
				);

				// 弾の外側
				Novice::DrawEllipse(
					(int)beams[beamDrawIndex].x,
					(int)beams[beamDrawIndex].y,
					12,
					12,
					0.0f,
					0x00FFFFFF,
					kFillModeSolid
				);

				Novice::DrawEllipse(
					(int)beams[beamDrawIndex].x,
					(int)beams[beamDrawIndex].y,
					6,
					6,
					0.0f,
					WHITE,
					kFillModeSolid
				);
			}
		}

		// レーザー描画
		for (int laserDrawIndex = 0; laserDrawIndex < kMaxBoxes; laserDrawIndex++) {

			if (lasers[laserDrawIndex].isShot) {

				float endX = lasers[laserDrawIndex].x + lasers[laserDrawIndex].velocityX * lasers[laserDrawIndex].length;
				float endY = lasers[laserDrawIndex].y + lasers[laserDrawIndex].velocityY * lasers[laserDrawIndex].length;

				float sideX = -lasers[laserDrawIndex].velocityY;
				float sideY = lasers[laserDrawIndex].velocityX;

				float outerWidth = 14.0f;

				// レーザーの光（ぼかし画像 2400x100 をレーザーの向きに合わせて伸ばして描く）
				float laserGlowHalfWidth = 20.0f;   // 光の太さの半分
				float laserGlowPad = 30.0f;         // レーザーの前後にはみ出す長さ

				float glowStartX = lasers[laserDrawIndex].x - lasers[laserDrawIndex].velocityX * laserGlowPad;
				float glowStartY = lasers[laserDrawIndex].y - lasers[laserDrawIndex].velocityY * laserGlowPad;
				float glowEndX = endX + lasers[laserDrawIndex].velocityX * laserGlowPad;
				float glowEndY = endY + lasers[laserDrawIndex].velocityY * laserGlowPad;

				Novice::DrawQuad(
					(int)(glowStartX - sideX * laserGlowHalfWidth), (int)(glowStartY - sideY * laserGlowHalfWidth),  // 左上
					(int)(glowEndX - sideX * laserGlowHalfWidth), (int)(glowEndY - sideY * laserGlowHalfWidth),      // 右上
					(int)(glowStartX + sideX * laserGlowHalfWidth), (int)(glowStartY + sideY * laserGlowHalfWidth),  // 左下
					(int)(glowEndX + sideX * laserGlowHalfWidth), (int)(glowEndY + sideY * laserGlowHalfWidth),      // 右下
					0, 0, 2400, 100,
					bokasi2Texture,
					0x33FFFFFF
				);

				int outerX1 = (int)(lasers[laserDrawIndex].x + sideX * outerWidth);
				int outerY1 = (int)(lasers[laserDrawIndex].y + sideY * outerWidth);

				int outerX2 = (int)(lasers[laserDrawIndex].x - sideX * outerWidth);
				int outerY2 = (int)(lasers[laserDrawIndex].y - sideY * outerWidth);

				int outerX3 = (int)(endX + sideX * outerWidth);
				int outerY3 = (int)(endY + sideY * outerWidth);

				int outerX4 = (int)(endX - sideX * outerWidth);
				int outerY4 = (int)(endY - sideY * outerWidth);

				Novice::DrawTriangle(
					outerX1, outerY1,
					outerX2, outerY2,
					outerX3, outerY3,
					0x00FFFFFF,
					kFillModeSolid
				);

				Novice::DrawTriangle(
					outerX2, outerY2,
					outerX3, outerY3,
					outerX4, outerY4,
					0x00FFFFFF,
					kFillModeSolid
				);

				float innerWidth = 5.0f;

				int innerX1 = (int)(lasers[laserDrawIndex].x + sideX * innerWidth);
				int innerY1 = (int)(lasers[laserDrawIndex].y + sideY * innerWidth);

				int innerX2 = (int)(lasers[laserDrawIndex].x - sideX * innerWidth);
				int innerY2 = (int)(lasers[laserDrawIndex].y - sideY * innerWidth);

				int innerX3 = (int)(endX + sideX * innerWidth);
				int innerY3 = (int)(endY + sideY * innerWidth);

				int innerX4 = (int)(endX - sideX * innerWidth);
				int innerY4 = (int)(endY - sideY * innerWidth);

				Novice::DrawTriangle(
					innerX1, innerY1,
					innerX2, innerY2,
					innerX3, innerY3,
					WHITE,
					kFillModeSolid
				);

				Novice::DrawTriangle(
					innerX2, innerY2,
					innerX3, innerY3,
					innerX4, innerY4,
					WHITE,
					kFillModeSolid
				);
			}
		}

		// 第3形態のバリア（弾が当たったときだけ見える）
		if (bossBarrier > 0 && barrierHitTimer > 0) {

			float barrierRatio = (float)bossBarrier / (float)kBossBarrierMax;
			float barrierShow = (float)barrierHitTimer / (float)kBarrierShowFrames;   // 1から0へ、だんだん消えていく
			float barrierDrawRadius = bossRadius + kBossBarrierExtraRadius;

			// 残りが少ないほど薄く、当たってから時間がたつほど薄くなる
			unsigned int barrierFillAlpha = (unsigned int)((0x20 + 0x40 * barrierRatio) * barrierShow);
			unsigned int barrierLineAlpha = (unsigned int)((0x70 + 0x8F * barrierRatio) * barrierShow);

			Novice::DrawEllipse(
				(int)bossX + screenShakeX,
				(int)bossY + screenShakeY,
				(int)barrierDrawRadius,
				(int)barrierDrawRadius,
				0.0f,
				0x66CCFF00 | barrierFillAlpha,
				kFillModeSolid
			);

			Novice::DrawEllipse(
				(int)bossX + screenShakeX,
				(int)bossY + screenShakeY,
				(int)barrierDrawRadius,
				(int)barrierDrawRadius,
				0.0f,
				0xCCEEFF00 | barrierLineAlpha,
				kFillModeWireFrame
			);

			Novice::DrawEllipse(
				(int)bossX + screenShakeX,
				(int)bossY + screenShakeY,
				(int)(barrierDrawRadius - 10.0f),
				(int)(barrierDrawRadius - 10.0f),
				0.0f,
				0x66CCFF00 | (unsigned int)(0x60 * barrierShow),
				kFillModeWireFrame
			);

		}

		// バリアが割れたときの演出
		if (bossBarrierBreakTimer > 0) {

			float breakAge = (float)(30 - bossBarrierBreakTimer);
			float breakRate = (float)bossBarrierBreakTimer / 30.0f;
			float breakBaseRadius = bossRadius + kBossBarrierExtraRadius;

			// 割れた瞬間に、バリア全体が白く光る
			if (bossBarrierBreakTimer > 24) {

				Novice::DrawEllipse(
					(int)bossX + screenShakeX,
					(int)bossY + screenShakeY,
					(int)breakBaseRadius,
					(int)breakBaseRadius,
					0.0f,
					0xFFFFFF00 | (unsigned int)(0xC0 * (float)(bossBarrierBreakTimer - 24) / 6.0f),
					kFillModeSolid
				);
			}

			// 外へ広がる輪を2つ（少しずらして出す）
			for (int breakRingIndex = 0; breakRingIndex < 2; breakRingIndex++) {

				float breakRingRadius = breakBaseRadius + (breakAge - (float)breakRingIndex * 4.0f) * 14.0f;

				if (breakRingRadius > breakBaseRadius) {

					Novice::DrawEllipse(
						(int)bossX + screenShakeX,
						(int)bossY + screenShakeY,
						(int)breakRingRadius,
						(int)breakRingRadius,
						0.0f,
						0xCCEEFF00 | (unsigned int)(0xFF * breakRate),
						kFillModeWireFrame
					);
				}
			}
		}

		// バリアの破片（回りながら外へ飛んで、だんだん消える）
		for (int shardDrawIndex = 0; shardDrawIndex < kMaxBarrierShards; shardDrawIndex++) {

			if (!barrierShards[shardDrawIndex].isExist) {
				continue;
			}

			float shardRate = (float)barrierShards[shardDrawIndex].life / (float)kBarrierShardLife;
			float shardSize = barrierShards[shardDrawIndex].size * (0.5f + 0.5f * shardRate);
			float shardAngle = barrierShards[shardDrawIndex].angle;

			float shardX = barrierShards[shardDrawIndex].x + (float)screenShakeX;
			float shardY = barrierShards[shardDrawIndex].y + (float)screenShakeY;

			// 形がいびつな三角形にする
			int shardX1 = (int)(shardX + cosf(shardAngle) * shardSize);
			int shardY1 = (int)(shardY + sinf(shardAngle) * shardSize);
			int shardX2 = (int)(shardX + cosf(shardAngle + 2.3f) * shardSize * 0.6f);
			int shardY2 = (int)(shardY + sinf(shardAngle + 2.3f) * shardSize * 0.6f);
			int shardX3 = (int)(shardX + cosf(shardAngle + 4.0f) * shardSize * 0.8f);
			int shardY3 = (int)(shardY + sinf(shardAngle + 4.0f) * shardSize * 0.8f);

			unsigned int shardAlpha = (unsigned int)(0xFF * shardRate);

			Novice::DrawTriangle(shardX1, shardY1, shardX2, shardY2, shardX3, shardY3, 0x88DDFF00 | shardAlpha, kFillModeSolid);
			Novice::DrawTriangle(shardX1, shardY1, shardX2, shardY2, shardX3, shardY3, 0xFFFFFF00 | shardAlpha, kFillModeWireFrame);
		}

		// 無敵中はボスのまわりに青い輪を出す（第3形態の登場演出中は出さない）
		if (bossIsInvincible && bossIntroStage == 0 && bossWarpTimer == 0) {

			Novice::DrawEllipse(
				(int)bossX + screenShakeX,
				(int)bossY + screenShakeY,
				(int)(bossRadius + 25.0f),
				(int)(bossRadius + 25.0f),
				0.0f,
				0x66CCFFFF,
				kFillModeWireFrame
			);
		}

		// 大技の描画に使う関数
		// 太いレーザーを描く（ボスから、向き beamAngle に伸びる）
		auto drawBossBeam = [&](float beamAngle, float beamHalfWidth) {

			float beamDirX = cosf(beamAngle);
			float beamDirY = sinf(beamAngle);
			float beamSideX = -beamDirY;
			float beamSideY = beamDirX;

			float beamStartX = bossX + (float)screenShakeX;
			float beamStartY = bossY + (float)screenShakeY;
			float beamEndX = beamStartX + beamDirX * kRotLaserLength;
			float beamEndY = beamStartY + beamDirY * kRotLaserLength;

			// 後ろのぼかし
			float beamGlow = beamHalfWidth * 1.8f;

			Novice::DrawQuad(
				(int)(beamStartX - beamSideX * beamGlow), (int)(beamStartY - beamSideY * beamGlow),
				(int)(beamEndX - beamSideX * beamGlow), (int)(beamEndY - beamSideY * beamGlow),
				(int)(beamStartX + beamSideX * beamGlow), (int)(beamStartY + beamSideY * beamGlow),
				(int)(beamEndX + beamSideX * beamGlow), (int)(beamEndY + beamSideY * beamGlow),
				0, 0, 2400, 100,
				bokasi2Texture,
				0xFF3333AA
			);

			// 外側の赤い部分と、中心の明るい部分
			for (int beamLayer = 0; beamLayer < 2; beamLayer++) {

				float beamLayerWidth = (beamLayer == 0) ? beamHalfWidth : beamHalfWidth * 0.4f;
				unsigned int beamLayerColor = (beamLayer == 0) ? 0xFF0000CC : 0xFF9999FF;

				Novice::DrawTriangle(
					(int)(beamStartX + beamSideX * beamLayerWidth), (int)(beamStartY + beamSideY * beamLayerWidth),
					(int)(beamEndX + beamSideX * beamLayerWidth), (int)(beamEndY + beamSideY * beamLayerWidth),
					(int)(beamEndX - beamSideX * beamLayerWidth), (int)(beamEndY - beamSideY * beamLayerWidth),
					beamLayerColor,
					kFillModeSolid
				);

				Novice::DrawTriangle(
					(int)(beamStartX + beamSideX * beamLayerWidth), (int)(beamStartY + beamSideY * beamLayerWidth),
					(int)(beamEndX - beamSideX * beamLayerWidth), (int)(beamEndY - beamSideY * beamLayerWidth),
					(int)(beamStartX - beamSideX * beamLayerWidth), (int)(beamStartY - beamSideY * beamLayerWidth),
					beamLayerColor,
					kFillModeSolid
				);
			}
			};

		// 線分の形のレーザーを描く（反射レーザー用。点 (x0,y0) から (x1,y1) まで）
		auto drawBeamSegment = [&](float x0, float y0, float x1, float y1, float segHalfWidth) {

			float segDx = x1 - x0;
			float segDy = y1 - y0;
			float segLength = sqrtf(segDx * segDx + segDy * segDy);

			if (segLength <= 0.0f || segHalfWidth <= 0.0f) {
				return;
			}

			float segSideX = -segDy / segLength;
			float segSideY = segDx / segLength;

			float segStartX = x0 + (float)screenShakeX;
			float segStartY = y0 + (float)screenShakeY;
			float segEndX = x1 + (float)screenShakeX;
			float segEndY = y1 + (float)screenShakeY;

			// 後ろのぼかし
			float segGlow = segHalfWidth * 1.8f;

			Novice::DrawQuad(
				(int)(segStartX - segSideX * segGlow), (int)(segStartY - segSideY * segGlow),
				(int)(segEndX - segSideX * segGlow), (int)(segEndY - segSideY * segGlow),
				(int)(segStartX + segSideX * segGlow), (int)(segStartY + segSideY * segGlow),
				(int)(segEndX + segSideX * segGlow), (int)(segEndY + segSideY * segGlow),
				0, 0, 2400, 100,
				bokasi2Texture,
				0xFF3333AA
			);

			// 外側の赤い部分と、中心の明るい部分
			for (int segLayer = 0; segLayer < 2; segLayer++) {

				float segLayerWidth = (segLayer == 0) ? segHalfWidth : segHalfWidth * 0.4f;
				unsigned int segLayerColor = (segLayer == 0) ? 0xFF0000CC : 0xFF9999FF;

				Novice::DrawTriangle(
					(int)(segStartX + segSideX * segLayerWidth), (int)(segStartY + segSideY * segLayerWidth),
					(int)(segEndX + segSideX * segLayerWidth), (int)(segEndY + segSideY * segLayerWidth),
					(int)(segEndX - segSideX * segLayerWidth), (int)(segEndY - segSideY * segLayerWidth),
					segLayerColor,
					kFillModeSolid
				);

				Novice::DrawTriangle(
					(int)(segStartX + segSideX * segLayerWidth), (int)(segStartY + segSideY * segLayerWidth),
					(int)(segEndX - segSideX * segLayerWidth), (int)(segEndY - segSideY * segLayerWidth),
					(int)(segStartX - segSideX * segLayerWidth), (int)(segStartY - segSideY * segLayerWidth),
					segLayerColor,
					kFillModeSolid
				);
			}
			};

		// 予告線を描く（レーザーが通る太さの範囲を細い線で見せる）
		auto drawBossWarningLine = [&](float beamAngle, float beamHalfWidth) {

			float warnDirX = cosf(beamAngle);
			float warnDirY = sinf(beamAngle);
			float warnSideX = -warnDirY;
			float warnSideY = warnDirX;

			float warnStartX = bossX + (float)screenShakeX;
			float warnStartY = bossY + (float)screenShakeY;
			float warnEndX = warnStartX + warnDirX * kRotLaserLength;
			float warnEndY = warnStartY + warnDirY * kRotLaserLength;

			Novice::DrawLine((int)warnStartX, (int)warnStartY, (int)warnEndX, (int)warnEndY, 0xFF0000FF);

			for (int warnSign = -1; warnSign <= 1; warnSign += 2) {

				Novice::DrawLine(
					(int)(warnStartX + warnSideX * beamHalfWidth * (float)warnSign), (int)(warnStartY + warnSideY * beamHalfWidth * (float)warnSign),
					(int)(warnEndX + warnSideX * beamHalfWidth * (float)warnSign), (int)(warnEndY + warnSideY * beamHalfWidth * (float)warnSign),
					0xFF000088
				);
			}
			};

		// 予告線を線分1本ぶん描く（反射レーザー用。跳ね返るたびに少しずつ薄くする）
		auto drawWarningSegment = [&](float x0, float y0, float x1, float y1, float beamHalfWidth, int bounceIndex) {

			float warnSegDx = x1 - x0;
			float warnSegDy = y1 - y0;
			float warnSegLength = sqrtf(warnSegDx * warnSegDx + warnSegDy * warnSegDy);

			if (warnSegLength <= 0.0f) {
				return;
			}

			float warnSegSideX = -warnSegDy / warnSegLength;
			float warnSegSideY = warnSegDx / warnSegLength;

			float warnSegStartX = x0 + (float)screenShakeX;
			float warnSegStartY = y0 + (float)screenShakeY;
			float warnSegEndX = x1 + (float)screenShakeX;
			float warnSegEndY = y1 + (float)screenShakeY;

			// 真ん中の線と、レーザーの太さを示す両脇の線（跳ね返るほど薄い）
			unsigned int warnCenterAlpha = 0xFF - (unsigned int)bounceIndex * 0x22;
			unsigned int warnSideAlpha = 0x88 - (unsigned int)bounceIndex * 0x14;

			Novice::DrawLine((int)warnSegStartX, (int)warnSegStartY, (int)warnSegEndX, (int)warnSegEndY, 0xFF000000 | warnCenterAlpha);

			for (int warnSegSign = -1; warnSegSign <= 1; warnSegSign += 2) {

				Novice::DrawLine(
					(int)(warnSegStartX + warnSegSideX * beamHalfWidth * (float)warnSegSign), (int)(warnSegStartY + warnSegSideY * beamHalfWidth * (float)warnSegSign),
					(int)(warnSegEndX + warnSegSideX * beamHalfWidth * (float)warnSegSign), (int)(warnSegEndY + warnSegSideY * beamHalfWidth * (float)warnSegSign),
					0xFF000000 | warnSideAlpha
				);
			}
			};

		// 溜めの演出（まわりから光の粒が集まって、中心の光の球が大きくなる）
		auto drawBossCharge = [&](int chargeTimer, int chargeFrames, unsigned int dotColor) {

			float chargeRate = (float)chargeTimer / (float)chargeFrames;

			for (int chargeDotIndex = 0; chargeDotIndex < 16; chargeDotIndex++) {

				float dotAngle = 6.2831853f * (float)chargeDotIndex / 16.0f + (float)chargeTimer * 0.12f;
				float dotDistance = (1.0f - chargeRate) * (320.0f + (float)(chargeDotIndex % 3) * 40.0f) + 40.0f;

				Novice::DrawEllipse(
					(int)(bossX + cosf(dotAngle) * dotDistance) + screenShakeX,
					(int)(bossY + sinf(dotAngle) * dotDistance) + screenShakeY,
					6,
					6,
					0.0f,
					dotColor,
					kFillModeSolid
				);
			}

			float chargeOrb = 15.0f + chargeRate * 100.0f + sinf((float)chargeTimer * 0.6f) * 6.0f * chargeRate;

			Novice::DrawEllipse((int)bossX + screenShakeX, (int)bossY + screenShakeY, (int)chargeOrb, (int)chargeOrb, 0.0f, 0xFF0000AA, kFillModeSolid);
			Novice::DrawEllipse((int)bossX + screenShakeX, (int)bossY + screenShakeY, (int)(chargeOrb * 0.5f), (int)(chargeOrb * 0.5f), 0.0f, 0xFFCCCCFF, kFillModeSolid);
			};

		// 消費された仲間が、四角の真ん中へ飛んでいく（近づくほど小さくなって、最後は薄れて消える）
		for (int megaGatherAllyDrawIndex = 0; megaGatherAllyDrawIndex < kMaxMegaGatherAllies; megaGatherAllyDrawIndex++) {

			if (!megaGatherAllies[megaGatherAllyDrawIndex].isExist) {
				continue;
			}

			float allyGatherT = (float)megaGatherAllies[megaGatherAllyDrawIndex].timer / (float)megaGatherAllies[megaGatherAllyDrawIndex].duration;

			if (allyGatherT < 0.0f) {
				allyGatherT = 0.0f;
			}

			float allyGatherX = 0.0f;
			float allyGatherY = 0.0f;
			megaGatherAllyPosition(megaGatherAllies[megaGatherAllyDrawIndex], allyGatherT, &allyGatherX, &allyGatherY);

			float allyGatherScale = 1.2f * (1.0f - 0.65f * allyGatherT);
			unsigned int allyGatherAlpha = 255;

			if (allyGatherT > 0.8f) {
				allyGatherAlpha = (unsigned int)(255.0f * (1.0f - allyGatherT) / 0.2f);
			}

			Novice::DrawSprite(
				(int)(allyGatherX - 32.0f * allyGatherScale) + screenShakeX,
				(int)(allyGatherY - 32.0f * allyGatherScale) + screenShakeY,
				allyTexture,
				allyGatherScale,
				allyGatherScale,
				0.0f,
				0xFFFFFF00 | allyGatherAlpha
			);
		}

		// 仲間のまわりの光の粒も、四角の真ん中へ集まっていく（尾を引きながら、近づくほど明るく）
		for (int megaGatherDrawIndex = 0; megaGatherDrawIndex < kMaxMegaGather; megaGatherDrawIndex++) {

			if (!megaGather[megaGatherDrawIndex].isExist) {
				continue;
			}

			float gatherT = (float)megaGather[megaGatherDrawIndex].timer / (float)megaGather[megaGatherDrawIndex].duration;

			if (gatherT < 0.0f) {
				gatherT = 0.0f;
			}

			// 尾（後ろの位置ほど小さく、薄く）
			for (int gatherTrailIndex = 3; gatherTrailIndex >= 1; gatherTrailIndex--) {

				float trailX = 0.0f;
				float trailY = 0.0f;
				megaGatherPosition(megaGather[megaGatherDrawIndex], gatherT - 0.035f * (float)gatherTrailIndex, &trailX, &trailY);

				unsigned int trailAlpha = (unsigned int)((float)(110 - gatherTrailIndex * 28) * (0.4f + gatherT * 0.6f));

				Novice::DrawEllipse(
					(int)trailX + screenShakeX,
					(int)trailY + screenShakeY,
					4 - gatherTrailIndex / 2,
					4 - gatherTrailIndex / 2,
					0.0f,
					0x66CCFF00 | trailAlpha,
					kFillModeSolid
				);
			}

			float gatherX = 0.0f;
			float gatherY = 0.0f;
			megaGatherPosition(megaGather[megaGatherDrawIndex], gatherT, &gatherX, &gatherY);

			unsigned int gatherAlpha = (unsigned int)(120.0f + 135.0f * gatherT);
			int gatherSize = 5 - (int)(gatherT * 2.0f);

			Novice::DrawEllipse((int)gatherX + screenShakeX, (int)gatherY + screenShakeY, gatherSize, gatherSize, 0.0f, 0x66CCFF00 | gatherAlpha, kFillModeSolid);
			Novice::DrawEllipse((int)gatherX + screenShakeX, (int)gatherY + screenShakeY, gatherSize / 2 + 1, gatherSize / 2 + 1, 0.0f, 0xFFFFFF00 | gatherAlpha, kFillModeSolid);
		}

		// 溜め技（超極太レーザー）の描画
		if (megaLaserState == 1) {

			// 溜め：まわりから光の粒が集まって、四角の真ん中の小さな丸がだんだん大きくなる
			float megaChargeRate = (float)megaLaserTimer / (float)kMegaChargeFrames;

			for (int megaDotIndex = 0; megaDotIndex < 16; megaDotIndex++) {

				float megaDotAngle = 6.2831853f * (float)megaDotIndex / 16.0f + (float)megaLaserTimer * 0.12f;
				float megaDotDistance = (1.0f - megaChargeRate) * (320.0f + (float)(megaDotIndex % 3) * 40.0f) + 40.0f;

				Novice::DrawEllipse(
					(int)(megaLaserX + cosf(megaDotAngle) * megaDotDistance) + screenShakeX,
					(int)(megaLaserY + sinf(megaDotAngle) * megaDotDistance) + screenShakeY,
					6,
					6,
					0.0f,
					0x66CCFFFF,
					kFillModeSolid
				);
			}

			float megaOrb = 8.0f + megaChargeRate * 110.0f + sinf((float)megaLaserTimer * 0.6f) * 6.0f * megaChargeRate;

			Novice::DrawEllipse((int)megaLaserX + screenShakeX, (int)megaLaserY + screenShakeY, (int)megaOrb, (int)megaOrb, 0.0f, 0x3399FFAA, kFillModeSolid);
			Novice::DrawEllipse((int)megaLaserX + screenShakeX, (int)megaLaserY + screenShakeY, (int)(megaOrb * 0.5f), (int)(megaOrb * 0.5f), 0.0f, 0xFFFFFFFF, kFillModeSolid);
		}
		else if (megaLaserState == 2) {

			// 出るときは8フレームで太くなり、消えるときは15フレームで細くなる
			float megaDrawGrow = (float)megaLaserTimer / 8.0f;
			float megaDrawFade = (float)(kMegaFireFrames - megaLaserTimer) / 15.0f;

			if (megaDrawGrow > 1.0f) {
				megaDrawGrow = 1.0f;
			}

			if (megaDrawFade < megaDrawGrow) {
				megaDrawGrow = megaDrawFade;
			}

			if (megaDrawGrow > 0.0f) {

				// 太さを少しだけ脈打たせる
				float megaHalfWidth = kMegaLaserHalfWidth * megaDrawGrow * (1.0f + sinf((float)megaLaserTimer * 0.8f) * 0.04f);

				float megaDrawDirX = cosf(megaLaserAngle);
				float megaDrawDirY = sinf(megaLaserAngle);
				float megaSideX = -megaDrawDirY;
				float megaSideY = megaDrawDirX;

				float megaStartX = megaLaserX + (float)screenShakeX;
				float megaStartY = megaLaserY + (float)screenShakeY;
				float megaEndX = megaStartX + megaDrawDirX * kMegaLaserLength;
				float megaEndY = megaStartY + megaDrawDirY * kMegaLaserLength;

				// 後ろのぼかし
				float megaGlow = megaHalfWidth * 1.8f;

				Novice::DrawQuad(
					(int)(megaStartX - megaSideX * megaGlow), (int)(megaStartY - megaSideY * megaGlow),
					(int)(megaEndX - megaSideX * megaGlow), (int)(megaEndY - megaSideY * megaGlow),
					(int)(megaStartX + megaSideX * megaGlow), (int)(megaStartY + megaSideY * megaGlow),
					(int)(megaEndX + megaSideX * megaGlow), (int)(megaEndY + megaSideY * megaGlow),
					0, 0, 2400, 100,
					bokasi2Texture,
					0x66CCFF99
				);

				// 外側の水色の部分と、中心の白い部分
				for (int megaLayer = 0; megaLayer < 2; megaLayer++) {

					float megaLayerWidth = (megaLayer == 0) ? megaHalfWidth : megaHalfWidth * 0.45f;
					unsigned int megaLayerColor = (megaLayer == 0) ? 0x66CCFFCC : 0xFFFFFFFF;

					Novice::DrawTriangle(
						(int)(megaStartX + megaSideX * megaLayerWidth), (int)(megaStartY + megaSideY * megaLayerWidth),
						(int)(megaEndX + megaSideX * megaLayerWidth), (int)(megaEndY + megaSideY * megaLayerWidth),
						(int)(megaEndX - megaSideX * megaLayerWidth), (int)(megaEndY - megaSideY * megaLayerWidth),
						megaLayerColor,
						kFillModeSolid
					);

					Novice::DrawTriangle(
						(int)(megaStartX + megaSideX * megaLayerWidth), (int)(megaStartY + megaSideY * megaLayerWidth),
						(int)(megaEndX - megaSideX * megaLayerWidth), (int)(megaEndY - megaSideY * megaLayerWidth),
						(int)(megaStartX - megaSideX * megaLayerWidth), (int)(megaStartY - megaSideY * megaLayerWidth),
						megaLayerColor,
						kFillModeSolid
					);
				}

				// レーザーの出る場所の光の球
				Novice::DrawEllipse((int)megaStartX, (int)megaStartY, (int)(megaHalfWidth * 1.1f), (int)(megaHalfWidth * 1.1f), 0.0f, 0x66CCFFCC, kFillModeSolid);
				Novice::DrawEllipse((int)megaStartX, (int)megaStartY, (int)(megaHalfWidth * 0.6f), (int)(megaHalfWidth * 0.6f), 0.0f, 0xFFFFFFFF, kFillModeSolid);
			}
		}

		// 縦レーザーの雨の描画（第3形態）
		if (bossState == 11) {

			if (bossRainStage == 0) {

				// 溜め
				drawBossCharge(bossRainTimer, kRainChargeFrames, 0xFF4444FF);
			}
			else if (bossRainStage == 1 || bossRainStage == 2) {

				for (int rainDrawIndex = 0; rainDrawIndex < kRainColumns; rainDrawIndex++) {

					if (!rainLaneOn[rainDrawIndex]) {
						continue;
					}

					int rainLaneLeft = (int)((float)rainDrawIndex * kRainColumnWidth);
					int rainLaneWidth = (int)kRainColumnWidth;

					if (bossRainStage == 1) {

						// 予告（最後の15フレームは点滅をやめて出しっぱなし）
						if ((bossRainFrame / 6) % 2 == 0 || bossRainFrame > kRainWarnFrames - 15) {
							Novice::DrawBox(rainLaneLeft, 0, rainLaneWidth, 1180, 0.0f, 0xFF303040, kFillModeSolid);
						}
					}
					else {

						// 出るときは4フレームで太くなり、消えるときは8フレームで細くなる
						int rainFireFrame = bossRainFrame - kRainWarnFrames;
						float rainGrow = (float)(rainFireFrame + 1) / 4.0f;
						float rainFade = (float)(kRainFireFrames - rainFireFrame) / 8.0f;

						if (rainGrow > 1.0f) {
							rainGrow = 1.0f;
						}

						if (rainFade < rainGrow) {
							rainGrow = rainFade;
						}

						int rainBeamWidth = (int)((float)rainLaneWidth * 0.9f * rainGrow);
						int rainBeamX = rainLaneLeft + (rainLaneWidth - rainBeamWidth) / 2;

						Novice::DrawBox(rainBeamX, 0, rainBeamWidth, 1180, 0.0f, 0xFF2020DD, kFillModeSolid);
						Novice::DrawBox(rainBeamX + rainBeamWidth / 4, 0, rainBeamWidth / 2, 1180, 0.0f, 0xFFC0C0FF, kFillModeSolid);
					}
				}
			}
		}

		// もやの描画（操作反転）
		for (int fogDrawIndex = 0; fogDrawIndex < kMaxFogs; fogDrawIndex++) {

			if (!fogClouds[fogDrawIndex].isExist) {
				continue;
			}

			float fogFade = (fogClouds[fogDrawIndex].life > 60) ? 1.0f : (float)fogClouds[fogDrawIndex].life / 60.0f;
			float fogPulse = 1.0f + 0.08f * sinf((float)fogClouds[fogDrawIndex].life * 0.2f + (float)fogDrawIndex);
			int fogDrawRadius = (int)(kFogRadius * fogPulse);
			int fogDrawX = (int)fogClouds[fogDrawIndex].x + screenShakeX;
			int fogDrawY = (int)fogClouds[fogDrawIndex].y + screenShakeY;

			Novice::DrawEllipse(fogDrawX, fogDrawY, fogDrawRadius + 14, fogDrawRadius + 14, 0.0f, 0x6622AA00 | (unsigned int)(40.0f * fogFade), kFillModeSolid);
			Novice::DrawEllipse(fogDrawX, fogDrawY, fogDrawRadius, fogDrawRadius, 0.0f, 0x8844CC00 | (unsigned int)(110.0f * fogFade), kFillModeSolid);
			Novice::DrawEllipse(fogDrawX, fogDrawY, fogDrawRadius / 2, fogDrawRadius / 2, 0.0f, 0x22084400 | (unsigned int)(110.0f * fogFade), kFillModeSolid);
		}

		// 操作反転しているプレイヤーのまわりの輪（終わりが近いと点滅する）
		if (playerReverseTimer > 0 && (playerReverseTimer > 60 || (playerReverseTimer / 6) % 2 == 0)) {

			for (int reverseDotIndex = 0; reverseDotIndex < 8; reverseDotIndex++) {

				float reverseDotAngle = 6.2832f * (float)reverseDotIndex / 8.0f - (float)playerReverseTimer * 0.1f;

				Novice::DrawEllipse(
					(int)(playerX + cosf(reverseDotAngle) * 62.0f) + screenShakeX,
					(int)(playerY + sinf(reverseDotAngle) * 62.0f) + screenShakeY,
					6, 6, 0.0f, 0xCC66FFFF, kFillModeSolid
				);
			}

			Novice::DrawEllipse((int)playerX + screenShakeX, (int)playerY + screenShakeY, 62, 62, 0.0f, 0xAA44FF99, kFillModeWireFrame);
		}

		// 操作反転の溜めの描画（第3形態）
		if (bossState == 14 && bossFogTimer < kFogChargeFrames) {
			drawBossCharge(bossFogTimer, kFogChargeFrames, 0xAA44FFFF);
		}

		// スナイプの描画（第3形態）
		if (bossState == 13) {

			if (bossSnipeStage == 0) {

				// 溜め
				drawBossCharge(bossSnipeFrame, kSnipeChargeFrames, 0xFF4444FF);
			}
			else if (bossSnipeStage == 1) {

				// 追いかける細い線と、プレイヤーの照準
				drawBossWarningLine(bossSnipeAngle, 4.0f);
				Novice::DrawEllipse((int)playerX + screenShakeX, (int)playerY + screenShakeY, 70, 70, 0.0f, 0xFF4040AA, kFillModeWireFrame);
			}
			else if (bossSnipeStage == 2) {

				// ロックオン（太い線が点滅して、最後は出しっぱなし）
				if ((bossSnipeFrame / 3) % 2 == 0 || bossSnipeFrame > kSnipeLockFrames - 10) {
					drawBossWarningLine(bossSnipeAngle, kSnipeBeamHalfWidth);
				}

				Novice::DrawEllipse((int)playerX + screenShakeX, (int)playerY + screenShakeY, 50, 50, 0.0f, 0xFF2020FF, kFillModeWireFrame);
			}
			else if (bossSnipeStage == 3) {

				// 発射（出るときは3フレームで太くなり、消えるときは5フレームで細くなる）
				float snipeGrow = (float)(bossSnipeFrame + 1) / 3.0f;
				float snipeFade = (float)(kSnipeFireFrames - bossSnipeFrame) / 5.0f;

				if (snipeGrow > 1.0f) {
					snipeGrow = 1.0f;
				}

				if (snipeFade < snipeGrow) {
					snipeGrow = snipeFade;
				}

				drawBossBeam(bossSnipeAngle, kSnipeBeamHalfWidth * snipeGrow);
			}
		}

		// 吸い込み＋爆発の描画（第3形態）
		if (bossState == 12) {

			int suckCenterX = (int)bossX + screenShakeX;
			int suckCenterY = (int)bossY + screenShakeY;
			int suckR = (int)kSuckBlastRadius;

			if (bossSuckStage == 0) {

				// 溜め
				drawBossCharge(bossSuckTimer, kSuckChargeFrames, 0xFF4444FF);
			}
			else if (bossSuckStage == 1) {

				// 吸い込みの輪（外から内へ縮んでいく。ボスに近いほど濃くなる）
				for (int suckRingIndex = 0; suckRingIndex < 4; suckRingIndex++) {

					float suckRingRate = (float)((bossSuckFrame * 3 + suckRingIndex * 30) % 120) / 120.0f;
					int suckRingRadius = (int)(900.0f * (1.0f - suckRingRate) + bossRadius);
					unsigned int suckRingAlpha = (unsigned int)(40.0f + suckRingRate * 180.0f);

					Novice::DrawEllipse(suckCenterX, suckCenterY, suckRingRadius, suckRingRadius, 0.0f, 0xAA66FF00 | suckRingAlpha, kFillModeWireFrame);
				}

				// 吸い込みの線（ボスに向かって集まってくる）
				for (int suckLineIndex = 0; suckLineIndex < 14; suckLineIndex++) {

					float suckLineAngle = (float)suckLineIndex * 6.2832f / 14.0f + (float)bossSuckFrame * 0.03f;
					float suckLineRate = (float)((bossSuckFrame * 4 + suckLineIndex * 37) % 100) / 100.0f;
					float suckLineOuter = 900.0f * (1.0f - suckLineRate) + bossRadius + 80.0f;
					float suckLineInner = suckLineOuter - 110.0f;

					if (suckLineInner < bossRadius) {
						suckLineInner = bossRadius;
					}

					Novice::DrawLine(
						suckCenterX + (int)(cosf(suckLineAngle) * suckLineOuter),
						suckCenterY + (int)(sinf(suckLineAngle) * suckLineOuter),
						suckCenterX + (int)(cosf(suckLineAngle) * suckLineInner),
						suckCenterY + (int)(sinf(suckLineAngle) * suckLineInner),
						0xCCAAFFCC
					);
				}

				// 爆発の範囲（最初は細い線だけ。最後の予告のあいだは、赤く点滅して中が広がっていく）
				int suckWarnFrame = bossSuckFrame - (kSuckPullFrames - kSuckWarnFrames);

				if (suckWarnFrame < 0) {

					Novice::DrawEllipse(suckCenterX, suckCenterY, suckR, suckR, 0.0f, 0xFF404060, kFillModeWireFrame);
				}
				else {

					// 最後の15フレームは点滅をやめて出しっぱなし
					if ((suckWarnFrame / 6) % 2 == 0 || suckWarnFrame > kSuckWarnFrames - 15) {
						Novice::DrawEllipse(suckCenterX, suckCenterY, suckR, suckR, 0.0f, 0xFF303040, kFillModeSolid);
					}

					int suckWarnInner = (int)(kSuckBlastRadius * (float)(suckWarnFrame + 1) / (float)kSuckWarnFrames);

					Novice::DrawEllipse(suckCenterX, suckCenterY, suckWarnInner, suckWarnInner, 0.0f, 0xFF303050, kFillModeSolid);
					Novice::DrawEllipse(suckCenterX, suckCenterY, suckR, suckR, 0.0f, 0xFF4040FF, kFillModeWireFrame);
				}
			}
			else {

				// 爆発：広がる衝撃の輪と、bakuhatu.png の爆発
				float suckBlastRate = (float)(bossSuckFrame + 1) / (float)kSuckBlastFrames;

				if (suckBlastRate > 1.0f) {
					suckBlastRate = 1.0f;
				}

				int suckShockRadius = (int)(kSuckBlastRadius * (0.3f + 0.7f * suckBlastRate));
				unsigned int suckShockAlpha = (unsigned int)(255.0f * (1.0f - suckBlastRate));

				Novice::DrawEllipse(suckCenterX, suckCenterY, suckShockRadius, suckShockRadius, 0.0f, 0xFFAA4400 | suckShockAlpha, kFillModeSolid);
				Novice::DrawEllipse(suckCenterX, suckCenterY, suckShockRadius, suckShockRadius, 0.0f, 0xFFFFFF00 | suckShockAlpha, kFillModeWireFrame);

				int suckBlastFrameNo = bossSuckFrame * 9 / kSuckBlastFrames;

				if (suckBlastFrameNo > 8) {
					suckBlastFrameNo = 8;
				}

				float suckBlastScale = kSuckBlastRadius * 2.0f / 124.0f;
				int suckBlastHalf = (int)(62.0f * suckBlastScale);

				Novice::DrawSpriteRect(
					suckCenterX - suckBlastHalf,
					suckCenterY - suckBlastHalf,
					suckBlastFrameNo * 124,
					0,
					124,
					124,
					bakuhatuTexture,
					(124.0f / 1116.0f) * suckBlastScale,
					suckBlastScale,
					0.0f,
					WHITE
				);
			}
		}

		// 十字レーザーの描画
		if (bossState == 7) {

			if (bossBigTimer <= kBigChargeFrames) {

				drawBossCharge(bossBigTimer, kBigChargeFrames, 0xFF4444FF);
			}
			else {

				int crossTime = bossBigTimer - kBigChargeFrames - 1;
				int crossWave = crossTime / (kCrossWarnFrames + kCrossFireFrames);
				int crossInWave = crossTime % (kCrossWarnFrames + kCrossFireFrames);

				// 3回目（回転するレーザー）は、1・2回目より長く出す
				if (crossWave >= 2) {
					crossWave = 2;
					crossInWave = crossTime - 2 * (kCrossWarnFrames + kCrossFireFrames);
				}

				if (crossTime < kCrossTotalFrames) {

					int crossBeamCount = (crossWave == 2) ? 8 : 4;

					for (int crossDrawIndex = 0; crossDrawIndex < crossBeamCount; crossDrawIndex++) {

						float crossAngle = crossBeamAngle(crossWave, crossDrawIndex, crossInWave);

						if (crossInWave < kCrossWarnFrames) {

							// 予告（最後の15フレームは点滅をやめて出しっぱなし）
							if ((crossInWave / 6) % 2 == 0 || crossInWave > kCrossWarnFrames - 15) {
								drawBossWarningLine(crossAngle, kCrossLaserWidth * 0.5f);
							}
						}
						else {

							// 出るときは4フレームで太くなり、消えるときは8フレームで細くなる
							float crossGrow = (float)(crossInWave - kCrossWarnFrames + 1) / 4.0f;
							float crossFade = (float)(kCrossWarnFrames + ((crossWave == 2) ? kCrossRotateFireFrames : kCrossFireFrames) - crossInWave) / 8.0f;

							if (crossGrow > 1.0f) {
								crossGrow = 1.0f;
							}

							if (crossFade < crossGrow) {
								crossGrow = crossFade;
							}

							drawBossBeam(crossAngle, kCrossLaserWidth * 0.5f * crossGrow);
						}
					}
				}
			}
		}

		// バリア爆発の描画
		if (bossState == 8) {

			// 溜め：バリアが光ってふくらむ
			if (bossBigTimer <= kBigChargeFrames) {

				float blastChargeRate = (float)bossBigTimer / (float)kBigChargeFrames;
				float blastSwell = bossRadius + kBossBarrierExtraRadius + blastChargeRate * 90.0f;
				unsigned int blastFlash = ((bossBigTimer / 5) % 2 == 0) ? 0xA0 : 0x50;

				drawBossCharge(bossBigTimer, kBigChargeFrames, 0x66CCFFFF);

				Novice::DrawEllipse((int)bossX + screenShakeX, (int)bossY + screenShakeY, (int)blastSwell, (int)blastSwell, 0.0f, 0x66CCFF00 | blastFlash, kFillModeSolid);
				Novice::DrawEllipse((int)bossX + screenShakeX, (int)bossY + screenShakeY, (int)blastSwell, (int)blastSwell, 0.0f, 0xCCEEFFFF, kFillModeWireFrame);
			}

			// 広がっていく輪（すき間の向きだけ輪が切れている）
			for (int blastDrawIndex = 0; blastDrawIndex < kBlastRings; blastDrawIndex++) {

				int blastDrawAge = bossBigTimer - (kBigChargeFrames + blastDrawIndex * kBlastRingInterval);

				if (blastDrawAge > 0) {

					float blastDrawRadius = 60.0f + (float)blastDrawAge * kBlastRingSpeed;

					if (blastDrawRadius < 1700.0f) {

						for (int ringSegment = 0; ringSegment < 72; ringSegment++) {

							float segAngle0 = 6.2831853f * (float)ringSegment / 72.0f;
							float segAngle1 = 6.2831853f * (float)(ringSegment + 1) / 72.0f;

							float segDiff = (segAngle0 + segAngle1) * 0.5f - blastGapAngle[blastDrawIndex];

							while (segDiff > 3.14159265f) {
								segDiff -= 6.2831853f;
							}

							while (segDiff < -3.14159265f) {
								segDiff += 6.2831853f;
							}

							// すき間の部分は描かない
							if (fabsf(segDiff) <= kBlastGapHalf) {
								continue;
							}

							for (int ringLayer = -1; ringLayer <= 1; ringLayer++) {

								float layerRadius = blastDrawRadius + (float)ringLayer * 10.0f;

								Novice::DrawLine(
									(int)(bossX + cosf(segAngle0) * layerRadius) + screenShakeX,
									(int)(bossY + sinf(segAngle0) * layerRadius) + screenShakeY,
									(int)(bossX + cosf(segAngle1) * layerRadius) + screenShakeX,
									(int)(bossY + sinf(segAngle1) * layerRadius) + screenShakeY,
									(ringLayer == 0) ? 0xFFFFFFFF : 0x66CCFFAA
								);
							}
						}
					}
				}
			}
		}

		// 全画面ビームの描画
		if (bossState == 9) {

			float fullSafeX = (fullBeamSafeSide == 0) ? 0.0f : 1920.0f - kFullBeamSafeW;
			float fullSafeY = 1180.0f - kFullBeamSafeH;

			if (bossBigTimer <= kFullBeamChargeFrames) {
				drawBossCharge(bossBigTimer, kFullBeamChargeFrames, 0xFF4444FF);
			}

			// 溜めの途中から、安全地帯以外が赤くなっていく
			if (bossBigTimer > 30) {

				unsigned int fullAlpha = 0x10;

				if (bossBigTimer <= kFullBeamChargeFrames) {
					fullAlpha = 0x10 + (unsigned int)((bossBigTimer - 30) * 0x40 / (kFullBeamChargeFrames - 30));
				}
				else if (bossBigTimer <= kFullBeamChargeFrames + kFullBeamFireFrames) {
					fullAlpha = (bossBigTimer % 2 == 0) ? 0xC0 : 0xE0;
				}
				else {
					fullAlpha = 0xC0 - (unsigned int)((bossBigTimer - kFullBeamChargeFrames - kFullBeamFireFrames) * 0xC0 / 30);
				}

				// 上の部分
				Novice::DrawBox(0, 0, 1920, (int)fullSafeY, 0.0f, 0xFF000000 | fullAlpha, kFillModeSolid);

				// 安全地帯の横の部分
				Novice::DrawBox(
					(fullBeamSafeSide == 0) ? (int)kFullBeamSafeW : 0,
					(int)fullSafeY,
					1920 - (int)kFullBeamSafeW,
					(int)kFullBeamSafeH,
					0.0f,
					0xFF000000 | fullAlpha,
					kFillModeSolid
				);

				// 安全地帯の枠
				if (bossBigTimer <= kFullBeamChargeFrames + kFullBeamFireFrames) {

					Novice::DrawBox((int)fullSafeX, (int)fullSafeY, (int)kFullBeamSafeW, (int)kFullBeamSafeH, 0.0f, 0x66FF66FF, kFillModeWireFrame);
				}
			}

			// 発射中：ボスから全方向にビームが出る
			if (bossBigTimer > kFullBeamChargeFrames && bossBigTimer <= kFullBeamChargeFrames + kFullBeamFireFrames) {

				for (int fullBeamIndex = 0; fullBeamIndex < 8; fullBeamIndex++) {
					drawBossBeam(3.14159265f * 0.25f * (float)fullBeamIndex + 0.2f, 70.0f);
				}
			}
		}

		// 反射レーザーの描画
		if (bossState == 10) {

			if (bossBigTimer <= kBigChargeFrames) {

				drawBossCharge(bossBigTimer, kBigChargeFrames, 0xFF4444FF);
			}
			else {

				int reflectTime = bossBigTimer - kBigChargeFrames - 1;
				int reflectWave = reflectTime / (kReflectWarnFrames + kReflectFireFrames);
				int reflectInWave = reflectTime % (kReflectWarnFrames + kReflectFireFrames);

				if (reflectWave < kReflectWaves) {

					int reflectCount = reflectActiveCount;

					for (int reflectDrawIndex = 0; reflectDrawIndex < reflectCount; reflectDrawIndex++) {

						if (reflectInWave < kReflectWarnFrames) {

							// 予告線は、跳ね返りも含めた全部の道すじを出す
							// （最後の15フレームは点滅をやめて出しっぱなし）
							if (reflectInWave > 0 &&
								((reflectInWave / 6) % 2 == 0 || reflectInWave > kReflectWarnFrames - 15)) {

								float warnPathX[kReflectBounces + 2];
								float warnPathY[kReflectBounces + 2];

								calcReflectPath(reflectAngle[reflectDrawIndex], warnPathX, warnPathY);

								for (int warnPathSegIndex = 0; warnPathSegIndex <= kReflectBounces; warnPathSegIndex++) {

									drawWarningSegment(
										warnPathX[warnPathSegIndex], warnPathY[warnPathSegIndex],
										warnPathX[warnPathSegIndex + 1], warnPathY[warnPathSegIndex + 1],
										kReflectLaserWidth * 0.5f,
										warnPathSegIndex
									);
								}
							}
						}
						else {

							// 出るときは4フレームで太くなり、消えるときは8フレームで細くなる
							float reflectGrow = (float)(reflectInWave - kReflectWarnFrames + 1) / 4.0f;
							float reflectFade = (float)(kReflectWarnFrames + kReflectFireFrames - reflectInWave) / 8.0f;

							if (reflectGrow > 1.0f) {
								reflectGrow = 1.0f;
							}

							if (reflectFade < reflectGrow) {
								reflectGrow = reflectFade;
							}

							float drawPathX[kReflectBounces + 2];
							float drawPathY[kReflectBounces + 2];

							calcReflectPath(reflectAngle[reflectDrawIndex], drawPathX, drawPathY);

							for (int reflectDrawSeg = 0; reflectDrawSeg <= kReflectBounces; reflectDrawSeg++) {

								drawBeamSegment(
									drawPathX[reflectDrawSeg], drawPathY[reflectDrawSeg],
									drawPathX[reflectDrawSeg + 1], drawPathY[reflectDrawSeg + 1],
									kReflectLaserWidth * 0.5f * reflectGrow
								);
							}

							// 跳ね返る場所に光を出す
							for (int reflectFlashIndex = 1; reflectFlashIndex <= kReflectBounces; reflectFlashIndex++) {

								Novice::DrawEllipse(
									(int)drawPathX[reflectFlashIndex] + screenShakeX,
									(int)drawPathY[reflectFlashIndex] + screenShakeY,
									(int)(26.0f * reflectGrow),
									(int)(26.0f * reflectGrow),
									0.0f,
									0xFFCCCCFF,
									kFillModeSolid
								);
							}
						}
					}
				}
			}
		}

		// 回転レーザーの描画（赤い極太レーザー）
		if (bossState == 6) {

			// 溜め（レーザーを出す前に、ボスにエネルギーが集まる）
			if (bossRotLaserTimer <= kRotLaserWarningFrames) {

				// 0から1までの溜まり具合
				float chargeRate = (float)bossRotLaserTimer / (float)kRotLaserWarningFrames;

				// まわりから集まってくる光の粒（だんだん中心に寄ってくる）
				const int kChargeDots = 16;

				for (int chargeDotIndex = 0; chargeDotIndex < kChargeDots; chargeDotIndex++) {

					float dotAngle = 6.2831853f * (float)chargeDotIndex / (float)kChargeDots + (float)bossRotLaserTimer * 0.12f;
					float dotDistance = (1.0f - chargeRate) * (320.0f + (float)(chargeDotIndex % 3) * 40.0f) + 40.0f;

					Novice::DrawEllipse(
						(int)(bossX + cosf(dotAngle) * dotDistance) + screenShakeX,
						(int)(bossY + sinf(dotAngle) * dotDistance) + screenShakeY,
						6,
						6,
						0.0f,
						(chargeDotIndex % 2 == 0) ? 0xFF4444FF : 0xFFAAAAFF,
						kFillModeSolid
					);
				}

				// ボスの中心の光の球（だんだん大きく、脈打つ）
				float orbRadius = 15.0f + chargeRate * 100.0f + sinf((float)bossRotLaserTimer * 0.6f) * 6.0f * chargeRate;

				Novice::DrawEllipse(
					(int)bossX + screenShakeX,
					(int)bossY + screenShakeY,
					(int)orbRadius,
					(int)orbRadius,
					0.0f,
					0xFF0000AA,
					kFillModeSolid
				);

				Novice::DrawEllipse(
					(int)bossX + screenShakeX,
					(int)bossY + screenShakeY,
					(int)(orbRadius * 0.5f),
					(int)(orbRadius * 0.5f),
					0.0f,
					0xFFCCCCFF,
					kFillModeSolid
				);
			}

			for (int rotDrawIndex = 0; rotDrawIndex < 2; rotDrawIndex++) {

				float rotDrawAngle = bossRotLaserAngle + 3.14159265f * (float)rotDrawIndex;
				float rotDrawDirX = cosf(rotDrawAngle);
				float rotDrawDirY = sinf(rotDrawAngle);
				float rotSideX = -rotDrawDirY;
				float rotSideY = rotDrawDirX;

				float rotStartX = bossX + (float)screenShakeX;
				float rotStartY = bossY + (float)screenShakeY;
				float rotEndX = rotStartX + rotDrawDirX * kRotLaserLength;
				float rotEndY = rotStartY + rotDrawDirY * kRotLaserLength;

				if (bossRotLaserTimer <= kRotLaserWarningFrames) {

					// 予告線（点滅する。レーザーが通る太さの範囲を細い線で見せる）
					if ((bossRotLaserTimer / 6) % 2 == 0 || bossRotLaserTimer > kRotLaserWarningFrames - 20) {

						float rotHalf = kRotLaserWidth * 0.5f;

						Novice::DrawLine((int)rotStartX, (int)rotStartY, (int)rotEndX, (int)rotEndY, 0xFF0000FF);
						Novice::DrawLine((int)(rotStartX + rotSideX * rotHalf), (int)(rotStartY + rotSideY * rotHalf),
							(int)(rotEndX + rotSideX * rotHalf), (int)(rotEndY + rotSideY * rotHalf), 0xFF000088);
						Novice::DrawLine((int)(rotStartX - rotSideX * rotHalf), (int)(rotStartY - rotSideY * rotHalf),
							(int)(rotEndX - rotSideX * rotHalf), (int)(rotEndY - rotSideY * rotHalf), 0xFF000088);
					}
				}
				else {

					// 外側の赤い太いレーザー
					// 発射したあと10フレームかけて太くなる
					float rotGrow = (float)(bossRotLaserTimer - kRotLaserWarningFrames) / 10.0f;

					if (rotGrow > 1.0f) {
						rotGrow = 1.0f;
					}

					float rotOuter = kRotLaserWidth * 0.5f * rotGrow;

					// レーザーの後ろのぼかし（プレイヤーのレーザーと同じ bokasi2Texture を、レーザーの向きに合わせて伸ばして描く）
					float rotGlowHalfWidth = rotOuter * 1.8f;   // 光の太さの半分
					float rotGlowPad = 30.0f;                   // レーザーの前後にはみ出す長さ

					float rotGlowStartX = rotStartX - rotDrawDirX * rotGlowPad;
					float rotGlowStartY = rotStartY - rotDrawDirY * rotGlowPad;
					float rotGlowEndX = rotEndX + rotDrawDirX * rotGlowPad;
					float rotGlowEndY = rotEndY + rotDrawDirY * rotGlowPad;

					Novice::DrawQuad(
						(int)(rotGlowStartX - rotSideX * rotGlowHalfWidth), (int)(rotGlowStartY - rotSideY * rotGlowHalfWidth),  // 左上
						(int)(rotGlowEndX - rotSideX * rotGlowHalfWidth), (int)(rotGlowEndY - rotSideY * rotGlowHalfWidth),      // 右上
						(int)(rotGlowStartX + rotSideX * rotGlowHalfWidth), (int)(rotGlowStartY + rotSideY * rotGlowHalfWidth),  // 左下
						(int)(rotGlowEndX + rotSideX * rotGlowHalfWidth), (int)(rotGlowEndY + rotSideY * rotGlowHalfWidth),      // 右下
						0, 0, 2400, 100,
						bokasi2Texture,
						0xFF3333AA
					);

					Novice::DrawTriangle(
						(int)(rotStartX + rotSideX * rotOuter), (int)(rotStartY + rotSideY * rotOuter),
						(int)(rotEndX + rotSideX * rotOuter), (int)(rotEndY + rotSideY * rotOuter),
						(int)(rotEndX - rotSideX * rotOuter), (int)(rotEndY - rotSideY * rotOuter),
						0xFF0000CC,
						kFillModeSolid
					);

					Novice::DrawTriangle(
						(int)(rotStartX + rotSideX * rotOuter), (int)(rotStartY + rotSideY * rotOuter),
						(int)(rotEndX - rotSideX * rotOuter), (int)(rotEndY - rotSideY * rotOuter),
						(int)(rotStartX - rotSideX * rotOuter), (int)(rotStartY - rotSideY * rotOuter),
						0xFF0000CC,
						kFillModeSolid
					);

					// 中心の明るい部分
					float rotInner = kRotLaserWidth * 0.2f * rotGrow;

					Novice::DrawTriangle(
						(int)(rotStartX + rotSideX * rotInner), (int)(rotStartY + rotSideY * rotInner),
						(int)(rotEndX + rotSideX * rotInner), (int)(rotEndY + rotSideY * rotInner),
						(int)(rotEndX - rotSideX * rotInner), (int)(rotEndY - rotSideY * rotInner),
						0xFF9999FF,
						kFillModeSolid
					);

					Novice::DrawTriangle(
						(int)(rotStartX + rotSideX * rotInner), (int)(rotStartY + rotSideY * rotInner),
						(int)(rotEndX - rotSideX * rotInner), (int)(rotEndY - rotSideY * rotInner),
						(int)(rotStartX - rotSideX * rotInner), (int)(rotStartY - rotSideY * rotInner),
						0xFF9999FF,
						kFillModeSolid
					);
				}
			}
		}

		// ボス
		unsigned int bossColor = (bossPhase == 3) ? 0xFF8800FF : (bossPhase == 2) ? 0xAA00FFFF : RED;

		if (bossState == 1 || bossState == 2) {
			bossColor = WHITE;
		}

		// 目の色に合わせて、ボスをオーラで包む（ボス本体より先に描く）
		if (isRedEyeOpen) {

			// 色は RGB だけ。透明度は下で足す
			unsigned int eyeAuraColor = 0xFF222200;
			float eyeAuraPulse = sinf((float)bg3Timer * 0.15f) * 10.0f;

			// 薄い丸を重ねて、中心ほど濃くする
			for (int eyeAuraIndex = 0; eyeAuraIndex < 6; eyeAuraIndex++) {

				int eyeAuraSize = (int)(bossRadius * (1.9f - 0.15f * (float)eyeAuraIndex) + eyeAuraPulse);

				Novice::DrawEllipse(
					(int)bossX + screenShakeX,
					(int)bossY + screenShakeY,
					eyeAuraSize,
					eyeAuraSize,
					0.0f,
					eyeAuraColor | 0x22,
					kFillModeSolid
				);
			}
		}

		// ボスの危険な赤いオーラ
		if (bossState == 1) {

			float pulse = sinf((float)bossAttackTimer * 0.5f) * 15.0f;

			// 外側の大きなオーラ
			Novice::DrawEllipse(
				(int)bossX + screenShakeX,
				(int)bossY + screenShakeY,
				(int)(bossAuraRadius + 25.0f + pulse),
				(int)(bossAuraRadius + 25.0f + pulse),
				0.0f,
				0xFF0000FF,
				kFillModeWireFrame
			);

			// 中間のオーラ
			Novice::DrawEllipse(
				(int)bossX + screenShakeX,
				(int)bossY + screenShakeY,
				(int)(bossAuraRadius + pulse),
				(int)(bossAuraRadius + pulse),
				0.0f,
				0xFF2222FF,
				kFillModeWireFrame
			);

			// 内側のオーラ
			Novice::DrawEllipse(
				(int)bossX + screenShakeX,
				(int)bossY + screenShakeY,
				(int)(bossAuraRadius * 0.65f),
				(int)(bossAuraRadius * 0.65f),
				0.0f,
				0xFF4444FF,
				kFillModeWireFrame
			);

			// 危険を知らせるトゲ状の光
			for (int auraLineIndex = 0; auraLineIndex < 16; auraLineIndex++) {

				float angle = (float)auraLineIndex * 3.14159f / 8.0f;

				float innerRadius = bossAuraRadius * 0.75f;
				float outerRadius = bossAuraRadius + 35.0f + pulse;

				float innerX = bossX + cosf(angle) * innerRadius;
				float innerY = bossY + sinf(angle) * innerRadius;

				float outerX = bossX + cosf(angle) * outerRadius;
				float outerY = bossY + sinf(angle) * outerRadius;

				Novice::DrawLine(
					(int)innerX + screenShakeX,
					(int)innerY + screenShakeY,
					(int)outerX + screenShakeX,
					(int)outerY + screenShakeY,
					0xFF1111FF
				);
			}
		}

		// 突進前の警告線
		if (bossState == 1) {

			Novice::DrawLine(
				(int)bossX + screenShakeX,
				(int)bossY + screenShakeY,
				(int)playerX + screenShakeX,
				(int)playerY + screenShakeY,
				0xFF2222FF
			);
		}

		// 爆弾の描画
		for (int bombDrawIndex = 0; bombDrawIndex < kMaxBombs; bombDrawIndex++) {

			if (bombs[bombDrawIndex].isExist) {

				float x = bombs[bombDrawIndex].x + screenShakeX;
				float y = bombs[bombDrawIndex].y + screenShakeY;

				if (!bombs[bombDrawIndex].exploded) {

					int flash = bombs[bombDrawIndex].timer / 5 % 2;

					// 爆弾の膨張率を計算
					float expandRatio = 0.0f;
					if (!bombs[bombDrawIndex].isGlitch) {
						expandRatio = (45.0f - (float)bombs[bombDrawIndex].timer) / 45.0f;
					}
					if (expandRatio < 0.0f) expandRatio = 0.0f;
					if (expandRatio > 1.0f) expandRatio = 1.0f;

					float bombRadius = 18.0f + expandRatio * 11.0f;

					// 爆弾の本体（召喚された敵の自爆では描かない）
					if (!bombs[bombDrawIndex].isHideBody) {
						Novice::DrawEllipse(
							(int)x,
							(int)y,
							(int)bombRadius,
							(int)bombRadius,
							0.0f,
							0x171717FF,
							kFillModeSolid
						);

						// 爆弾の外側の光
						Novice::DrawEllipse(
							(int)x,
							(int)y,
							(int)bombRadius,
							(int)bombRadius,
							0.0f,
							flash == 0 ? 0xFF5500FF : 0xAA2200FF,
							kFillModeWireFrame
						);
					}
				}
				else if (bombs[bombDrawIndex].isGlitch) {

					// グリッチ爆発の中心フラッシュ
					if (bombs[bombDrawIndex].life > 8) {
						Novice::DrawEllipse(
							(int)x,
							(int)y,
							(int)(kGlitchBombExplosionRadius * 0.5f),
							(int)(kGlitchBombExplosionRadius * 0.5f),
							0.0f,
							WHITE,
							kFillModeSolid
						);
					}

					// 横方向にずれたデジタルノイズ
					for (int glitchLineIndex = 0; glitchLineIndex < 12; glitchLineIndex++) {

						int offsetX = rand() % 181 - 90;
						int offsetY = rand() % 141 - 70;
						int lineWidth = 18 + rand() % 70;
						int lineHeight = 4 + rand() % 8;

						unsigned int glitchColor = 0x00FFFFFF;
						if (glitchLineIndex % 4 == 0) {
							glitchColor = 0xFF2255FF;
						}
						else if (glitchLineIndex % 4 == 1) {
							glitchColor = 0xAA22FFFF;
						}
						else if (glitchLineIndex % 4 == 2) {
							glitchColor = WHITE;
						}

						Novice::DrawBox(
							(int)x + offsetX,
							(int)y + offsetY,
							lineWidth,
							lineHeight,
							0.0f,
							glitchColor,
							kFillModeSolid
						);
					}
				}
			}
		}

		// ボスの描画
		float bossSize = bossRadius;

		float bossCos = cosf(bossRotationAngle);
		float bossSin = sinf(bossRotationAngle);

		float cornerX[4] = {};
		float cornerY[4] = {};

		float localX[4] = {
			-bossSize,
			 bossSize,
			 bossSize,
			-bossSize
		};

		float localY[4] = {
			-bossSize,
			-bossSize,
			 bossSize,
			 bossSize
		};

		// 四角形の頂点を回転させる
		for (int cornerIndex = 0; cornerIndex < 4; cornerIndex++) {

			cornerX[cornerIndex] =
				bossX + localX[cornerIndex] * bossCos -
				localY[cornerIndex] * bossSin;

			cornerY[cornerIndex] =
				bossY + localX[cornerIndex] * bossSin +
				localY[cornerIndex] * bossCos;
		}

		// 第1形態は画像、第2・第3形態は今まで通りの四角形
		const float kBoss1ImageSize = 60.0f;                              // enemy.png の大きさ
		const float boss1Scale = bossRadius * 2.0f / kBoss1ImageSize;     // 当たり判定の大きさに合わせる（3倍）

		// 第3形態は、ボスの後ろに kakuse.png をつける（第2形態が去っていく間は出さない）
		if (bossPhase == 3 && bossIntroStage != 1) {

			Novice::DrawSpriteRect(
				(int)(bossX - 192) + screenShakeX,
				(int)(bossY - 192) + screenShakeY,
				((bg3Timer / 8) % 4) * 192,
				0,
				192,
				192,
				bossBackTexture,
				0.5f,   // 1コマ分の横比 0.25 × 2.0
				2.0f,
				0.0f,
				WHITE
			);
		}

		// 第1形態の登場演出：ワープ（渦）を描く。ボスはこの上に描く
		float warpBossRate = 1.0f;   // ボスの出てきぐあい（0 = まだ見えない、1 = 出きった）

		if (bossWarpTimer > 0) {

			int warpOpenStart = kBossWarpWaitFrames;
			int warpEmergeStart = warpOpenStart + kBossWarpOpenFrames;
			int warpCloseStart = warpEmergeStart + kBossWarpEmergeFrames;

			float warpSize = 0.0f;   // ワープの大きさ（0〜1）

			if (bossWarpTimer < warpOpenStart) {
				warpSize = 0.0f;
				warpBossRate = 0.0f;
			}
			else if (bossWarpTimer < warpEmergeStart) {
				float openRate = (float)(bossWarpTimer - warpOpenStart) / (float)kBossWarpOpenFrames;
				warpSize = 1.0f - (1.0f - openRate) * (1.0f - openRate);
				warpBossRate = 0.0f;
			}
			else if (bossWarpTimer < warpCloseStart) {
				warpSize = 1.0f;
				warpBossRate = (float)(bossWarpTimer - warpEmergeStart) / (float)kBossWarpEmergeFrames;
			}
			else {
				float closeRate = (float)(bossWarpTimer - warpCloseStart) / (float)kBossWarpCloseFrames;
				warpSize = 1.0f - closeRate * closeRate;
				warpBossRate = 1.0f;
			}

			if (warpSize > 0.0f) {

				int warpCenterX = (int)bossX + screenShakeX;
				int warpCenterY = (int)bossY + screenShakeY;
				float warpRadius = kBossWarpRadius * warpSize;
				float warpPulse = 0.5f + 0.5f * sinf((float)bossWarpTimer * 0.25f);

				// まわりのぼんやりした光
				Novice::DrawEllipse(warpCenterX, warpCenterY, (int)(warpRadius * 1.25f), (int)(warpRadius * 1.25f), 0.0f, 0x8855FF00 | (unsigned int)(30.0f + 25.0f * warpPulse), kFillModeSolid);

				// 中心の暗い穴
				Novice::DrawEllipse(warpCenterX, warpCenterY, (int)warpRadius, (int)warpRadius, 0.0f, 0x14052EE0, kFillModeSolid);
				Novice::DrawEllipse(warpCenterX, warpCenterY, (int)(warpRadius * 0.55f), (int)(warpRadius * 0.55f), 0.0f, 0x06000FFF, kFillModeSolid);

				// 回る渦のうで（外から中心へ巻き込まれる）
				for (int warpArmIndex = 0; warpArmIndex < 4; warpArmIndex++) {

					for (int warpDotIndex = 0; warpDotIndex < 20; warpDotIndex++) {

						float warpFrac = (float)warpDotIndex / 19.0f;
						float warpDotRadius = warpRadius * (0.1f + 0.9f * warpFrac);
						float warpAngle = (float)warpArmIndex * 1.5708f + (1.0f - warpFrac) * 3.4f + (float)bossWarpTimer * 0.14f;
						int warpDotSize = 3 + (int)(warpFrac * 5.0f);
						unsigned int warpDotAlpha = (unsigned int)(70.0f + 170.0f * warpFrac);

						Novice::DrawEllipse(
							warpCenterX + (int)(cosf(warpAngle) * warpDotRadius),
							warpCenterY + (int)(sinf(warpAngle) * warpDotRadius),
							warpDotSize, warpDotSize, 0.0f,
							0xCCAAFF00 | warpDotAlpha, kFillModeSolid);
					}
				}

				// ふちの輪（脈打つ）
				Novice::DrawEllipse(warpCenterX, warpCenterY, (int)warpRadius, (int)warpRadius, 0.0f, 0xBB88FFFF, kFillModeWireFrame);
				Novice::DrawEllipse(warpCenterX, warpCenterY, (int)(warpRadius * (0.8f + 0.1f * warpPulse)), (int)(warpRadius * (0.8f + 0.1f * warpPulse)), 0.0f, 0x66DDFFAA, kFillModeWireFrame);
			}
		}

		int bossDrawPhase = bossPhaseTransitionActive ? bossTransitionVisualPhase : bossPhase;

		if (bossDrawPhase == 1) {

			// ワープから出てくるまでは、ボスを描かない（四角形も出さない）
			if (warpBossRate > 0.0f) {

				// 突進の準備中と突進中は、赤くして知らせる
				unsigned int boss1Color = (bossState == 1 || bossState == 2) ? 0xFF6666FF : WHITE;

				// ワープから出てくるときは、小さく薄い状態から、だんだん大きく濃くなる
				float boss1WarpScale = 0.2f + 0.8f * warpBossRate;
				boss1Color = (boss1Color & 0xFFFFFF00) | (unsigned int)(255.0f * warpBossRate);

				Novice::DrawSprite(
					(int)(bossX - bossRadius * boss1WarpScale) + screenShakeX,
					(int)(bossY - bossRadius * boss1WarpScale) + screenShakeY,
					boss1Texture,
					boss1Scale * boss1WarpScale,
					boss1Scale * boss1WarpScale,
					0.0f,
					boss1Color
				);
			}
		}
		else if ((bossDrawPhase == 2 || bossDrawPhase == 3) && (bossState == 1 || bossState == 2)) {

			// 突進の準備中は、準備が進むほど次のコマへ。最後のコマ（8コマ目）になったら突進
			int chargeFrame = 7;

			if (bossState == 1) {

				chargeFrame = 0;

				if (bossChargeWarnMax > 0) {
					float chargeProgress = 1.0f - (float)bossAttackTimer / (float)bossChargeWarnMax;
					chargeFrame = (int)(chargeProgress * 8.0f);
				}

				if (chargeFrame < 0) { chargeFrame = 0; }
				if (chargeFrame > 7) { chargeFrame = 7; }
			}

			Novice::DrawSpriteRect(
				(int)(bossX - 123) + screenShakeX,
				(int)(bossY - 128) + screenShakeY,
				chargeFrame * 128,
				0,
				128,
				128,
				bossChargeTexture,
				0.24f,   // 待機（boss1.png）と同じ大きさ：1コマ分の横比 0.125 × 1.92
				2.0f,    // 縦は待機と同じ 2.0 倍
				0.0f,
				WHITE
			);
		}
		else if ((bossDrawPhase == 2 || bossDrawPhase == 3) && bossState == 15) {

			// 構えている間と近づく間は3枚目で止める。着いたら4〜7枚目でひっかく
			int slapDrawFrame = 2;

			if (bossSlapStage == 2) {
				slapDrawFrame = getSlapSwingFrame(bossSlapFrame);
			}

			Novice::DrawSpriteRect(
				(int)(bossX - kSlapDrawLeft) + screenShakeX,
				(int)(bossY - kSlapDrawTop) + screenShakeY,
				slapDrawFrame * 128,
				0,
				128,
				128,
				bossSlapSideLeft ? bossSlapTexture : bossSlapFlipTexture,
				(128.0f / 896.0f) * kSlapScaleX,
				kSlapScaleY,
				0.0f,
				WHITE
			);
		}
		else if ((bossDrawPhase == 2 || bossDrawPhase == 3) && bossState == 5) {

			// 召喚中は syoukan.png（手の紫の玉から敵が出る）
			Novice::DrawSpriteRect(
				(int)(bossX - 123) + screenShakeX,
				(int)(bossY - 128) + screenShakeY,
				((bossActionAnimTimer / kBossActionAnimStep) % 3) * 128,
				0,
				128,
				128,
				bossSummonTexture,
				kBossSpriteScaleX * 128.0f / 384.0f,
				kBossSpriteScaleY,
				0.0f,
				WHITE
			);
		}
		else if ((bossDrawPhase == 2 || bossDrawPhase == 3) &&
			(bossState == 6 || bossState == 7 || bossState == 9 || bossState == 10 || bossState == 11 || bossState == 13)) {

			// レーザーを撃つ技の間は bossreza.png
			Novice::DrawSpriteRect(
				(int)(bossX - 123) + screenShakeX,
				(int)(bossY - 128) + screenShakeY,
				((bossActionAnimTimer / kBossActionAnimStep) % 3) * 128,
				0,
				128,
				128,
				bossLaserTexture,
				kBossSpriteScaleX * 128.0f / 384.0f,
				kBossSpriteScaleY,
				0.0f,
				WHITE
			);
		}
		else if ((bossDrawPhase == 2 || bossDrawPhase == 3) && bossState == 0) {

			// 攻撃までの待機中はIdle
			if (bossAttackTimer > kBossMoveStartFrames) {

				Novice::DrawSpriteRect(
					(int)(bossX - 123) + screenShakeX,
					(int)(bossY - 128) + screenShakeY,
					bossIdleAnimationFrame * 128,
					0,
					128,
					128,
					bossIdleTexture,
					0.48f,
					2.0f,
					0.0f,
					WHITE
				);
			}
			// 右移動
			else if (bossSpeedX > 0.0f) {

				Novice::DrawSprite(
					(int)(bossX - 128) + screenShakeX,
					(int)(bossY - 128) + screenShakeY,
					bossRightTexture,
					2.0f,
					2.0f,
					0.0f,
					WHITE
				);
			}
			// 左移動
			else {

				Novice::DrawSprite(
					(int)(bossX - 128) + screenShakeX,
					(int)(bossY - 128) + screenShakeY,
					bossLeftTexture,
					2.0f,
					2.0f,
					0.0f,
					WHITE
				);
			}
		}
		else if (bossDrawPhase == 2 || bossDrawPhase == 3) {

			// 攻撃のあとや大技中など、ほかの絵がない間は待機の絵（四角形にはしない）
			Novice::DrawSpriteRect(
				(int)(bossX - 123) + screenShakeX,
				(int)(bossY - 128) + screenShakeY,
				bossIdleAnimationFrame * 128,
				0,
				128,
				128,
				bossIdleTexture,
				0.48f,
				2.0f,
				0.0f,
				WHITE
			);
		}
		else {

			// 四角形を描画
			Novice::DrawTriangle(
				(int)cornerX[0] + screenShakeX,
				(int)cornerY[0] + screenShakeY,
				(int)cornerX[1] + screenShakeX,
				(int)cornerY[1] + screenShakeY,
				(int)cornerX[2] + screenShakeX,
				(int)cornerY[2] + screenShakeY,
				bossColor,
				kFillModeSolid
			);

			Novice::DrawTriangle(
				(int)cornerX[0] + screenShakeX,
				(int)cornerY[0] + screenShakeY,
				(int)cornerX[2] + screenShakeX,
				(int)cornerY[2] + screenShakeY,
				(int)cornerX[3] + screenShakeX,
				(int)cornerY[3] + screenShakeY,
				bossColor,
				kFillModeSolid
			);
		}

		// 分身の描画（ボスと同じ四角形、色だけ紫がかった半透明）
		for (int cloneDrawIndex = 0; cloneDrawIndex < kMaxBossClones; cloneDrawIndex++) {

			if (!bossClones[cloneDrawIndex].isExist) {
				continue;
			}

			// 第1形態の分身は、同じ画像を紫がかった半透明で描く
			if (bossPhase == 1) {

				Novice::DrawSprite(
					(int)(bossClones[cloneDrawIndex].x - bossRadius) + screenShakeX,
					(int)(bossClones[cloneDrawIndex].y - bossRadius) + screenShakeY,
					boss1Texture,
					boss1Scale,
					boss1Scale,
					0.0f,
					0xAA66FFAA
				);

				continue;
			}

			// 第2形態の分身も、本体の突進と同じ絵（8コマ目）を紫がかった半透明で描く
			if (bossPhase == 2 || bossPhase == 3) {

				Novice::DrawSpriteRect(
					(int)(bossClones[cloneDrawIndex].x - 123) + screenShakeX,
					(int)(bossClones[cloneDrawIndex].y - 128) + screenShakeY,
					7 * 128,
					0,
					128,
					128,
					bossChargeTexture,
					0.24f,
					2.0f,
					0.0f,
					0xAA66FFAA
				);

				continue;
			}

			float cloneCornerX[4] = {};
			float cloneCornerY[4] = {};

			for (int cloneCornerIndex = 0; cloneCornerIndex < 4; cloneCornerIndex++) {

				cloneCornerX[cloneCornerIndex] =
					bossClones[cloneDrawIndex].x + localX[cloneCornerIndex] * bossCos -
					localY[cloneCornerIndex] * bossSin;

				cloneCornerY[cloneCornerIndex] =
					bossClones[cloneDrawIndex].y + localX[cloneCornerIndex] * bossSin +
					localY[cloneCornerIndex] * bossCos;
			}

			Novice::DrawTriangle(
				(int)cloneCornerX[0] + screenShakeX, (int)cloneCornerY[0] + screenShakeY,
				(int)cloneCornerX[1] + screenShakeX, (int)cloneCornerY[1] + screenShakeY,
				(int)cloneCornerX[2] + screenShakeX, (int)cloneCornerY[2] + screenShakeY,
				0xAA66FFAA,
				kFillModeSolid
			);

			Novice::DrawTriangle(
				(int)cloneCornerX[0] + screenShakeX, (int)cloneCornerY[0] + screenShakeY,
				(int)cloneCornerX[2] + screenShakeX, (int)cloneCornerY[2] + screenShakeY,
				(int)cloneCornerX[3] + screenShakeX, (int)cloneCornerY[3] + screenShakeY,
				0xAA66FFAA,
				kFillModeSolid
			);
		}

		// スローモーションの更新
		if (slowMotionTimer > 0) {
			slowMotionTimer--;
		}
		else {
			gameSpeed = 1.0f;
		}

		// シールドブレイク演出
		if (shieldBreakEffectTimer > 0) {


			// 演出が始まってから何フレーム経過したか
			int effectElapsed = kShieldBreakEffectMax - shieldBreakEffectTimer;

			// フェード用の透明度
			float effectAlpha = shieldBreakEffectTimer / 60.0f;

			if (shieldBreakEffectTimer < 20) {
				effectAlpha = shieldBreakEffectTimer / 20.0f;
			}

			// 波紋専用の拡大率
			float waveScale = 0.5f + effectElapsed * 0.04f;

			// フラッシュ専用の拡大率
			float flashScale = 2.0f - effectElapsed * 0.15f;

			if (flashScale < 0.0f) {
				flashScale = 0.0f;
			}

			// ボスの中心から広がる波
			Novice::DrawSprite(
				(int)(bossX - 256.0f * waveScale) + screenShakeX,
				(int)(bossY - 256.0f * waveScale) + screenShakeY,
				namiTexture,
				waveScale, waveScale,
				0.0f,
				0xFFFFFF00 | (unsigned int)(effectAlpha * 255.0f)
			);

		}

		// ダッシュ爆弾の爆発画像を描画
		for (int dashBombExplosionDrawIndex = 0;
			dashBombExplosionDrawIndex < kMaxBombs;
			dashBombExplosionDrawIndex++) {

			// 爆発している爆弾が存在する場合のみ描画
			if (bombs[dashBombExplosionDrawIndex].isExist &&
				bombs[dashBombExplosionDrawIndex].exploded &&
				!bombs[dashBombExplosionDrawIndex].isGlitch) {

				// 爆発のアニメーションフレームを計算
				int frame = (25 - bombs[dashBombExplosionDrawIndex].life) * 9 / 25;
				if (frame < 0) frame = 0;
				if (frame > 8) frame = 8;

				// 第3形態の突進の爆弾は、爆発の絵が最初は小さく、だんだん大きくなる（それ以外は今まで通りの大きさ）
				float explosionScaleNow = kExplosionScale;
				if (bombs[dashBombExplosionDrawIndex].isGrowExplosion) {
					float explosionGrow = (float)(25 - bombs[dashBombExplosionDrawIndex].life) / 25.0f;   // 爆発の最初から最後まで、ずっと大きくなり続ける
					if (explosionGrow < 0.0f) explosionGrow = 0.0f;
					if (explosionGrow > 1.0f) explosionGrow = 1.0f;
					explosionScaleNow = kExplosionScale * (0.25f + 1.25f * explosionGrow);   // 最後は今までの1.5倍の大きさになる
				}
				int explosionHalfNow = (int)(62.0f * explosionScaleNow);

				// 爆発画像の描画
				Novice::DrawSpriteRect(
					// (int)bombs[dashBombExplosionDrawIndex].x - kExplosionHalfSize + screenShakeX,
					(int)bombs[dashBombExplosionDrawIndex].x - explosionHalfNow + screenShakeX,
					// (int)bombs[dashBombExplosionDrawIndex].y - kExplosionHalfSize + screenShakeY,
					(int)bombs[dashBombExplosionDrawIndex].y - explosionHalfNow + screenShakeY,
					frame * 124,
					0,
					124,
					124,
					bakuhatuTexture,
					// (124.0f / 1116.0f) * kExplosionScale,
					(124.0f / 1116.0f) * explosionScaleNow,
					// kExplosionScale,
					explosionScaleNow,
					0.0f,
					WHITE
				);
			}
		}

		// ボスの爆発エフェクト描画
		for (int explosionDrawIndex = 0;
			explosionDrawIndex < kMaxBossExplosions;
			explosionDrawIndex++) {

			if (bossExplosions[explosionDrawIndex].isExist) {

				Novice::DrawEllipse(
					(int)bossExplosions[explosionDrawIndex].x + screenShakeX,
					(int)bossExplosions[explosionDrawIndex].y + screenShakeY,
					(int)bossExplosions[explosionDrawIndex].radius,
					(int)bossExplosions[explosionDrawIndex].radius,
					0.0f,
					0xFF4422FF,
					kFillModeWireFrame
				);

				Novice::DrawEllipse(
					(int)bossExplosions[explosionDrawIndex].x + screenShakeX,
					(int)bossExplosions[explosionDrawIndex].y + screenShakeY,
					(int)(bossExplosions[explosionDrawIndex].radius * 0.6f),
					(int)(bossExplosions[explosionDrawIndex].radius * 0.6f),
					0.0f,
					0xFFAA22FF,
					kFillModeWireFrame
				);
			}
		}

		for (int particleDrawIndex = 0;
			particleDrawIndex < kMaxBossExplosionParticles;
			particleDrawIndex++) {

			if (bossExplosionParticles[particleDrawIndex].isExist) {

				float x = bossExplosionParticles[particleDrawIndex].x;
				float y = bossExplosionParticles[particleDrawIndex].y;

				int particleSize = (int)bossExplosionParticles[particleDrawIndex].radius;

				float velocityX = bossExplosionParticles[particleDrawIndex].velocityX;
				float velocityY = bossExplosionParticles[particleDrawIndex].velocityY;

				float size = bossExplosionParticles[particleDrawIndex].size;

				// 火花の後ろに伸びる光
				Novice::DrawLine(
					(int)(x - velocityX * 1.5f) + screenShakeX,
					(int)(y - velocityY * 1.5f) + screenShakeY,
					(int)(x + velocityX * size * 0.5f) + screenShakeX,
					(int)(y + velocityY * size * 0.5f) + screenShakeY,
					bossExplosionParticles[particleDrawIndex].color
				);

				// 外側の火花
				Novice::DrawEllipse(
					(int)x + screenShakeX,
					(int)y + screenShakeY,
					particleSize,
					particleSize,
					0.0f,
					bossExplosionParticles[particleDrawIndex].color,
					kFillModeSolid
				);

				// 中心の明るい部分
				Novice::DrawEllipse(
					(int)x + screenShakeX,
					(int)y + screenShakeY,
					particleSize / 2,
					particleSize / 2,
					0.0f,
					WHITE,
					kFillModeSolid
				);
			}
		}

		// プレイヤーとボスの残像を共通処理で描画
		for (int afterDrawIndex = 0; afterDrawIndex < kMaxAfterImages; afterDrawIndex++) {

			if (afterImages[afterDrawIndex].isExist) {

				// プレイヤーの残像
				if (afterDrawIndex < kMaxPlayerAfterImages) {

					// 残像の寿命に合わせて透明度を下げる
					float afterImageRatio =
						(float)afterImages[afterDrawIndex].life / (float)kAfterImageLife;

					if (afterImageRatio < 0.0f) afterImageRatio = 0.0f;
					if (afterImageRatio > 1.0f) afterImageRatio = 1.0f;

					unsigned int afterImageAlpha =
						(unsigned int)(afterImageRatio * 100.0f);

					float outerScale = 0.18f;
					float innerScale = 0.13f;

					// 外側のぼかし
					Novice::DrawSprite(
						(int)(afterImages[afterDrawIndex].x - 63) + screenShakeX,
						(int)(afterImages[afterDrawIndex].y - 63) + screenShakeY,
						bokasiTexture,
						outerScale,
						outerScale,
						0.0f,
						(afterImageAlpha / 2) << 24 | 0x000033FF
					);

					// 内側のぼかし
					Novice::DrawSprite(
						(int)(afterImages[afterDrawIndex].x - 45) + screenShakeX,
						(int)(afterImages[afterDrawIndex].y - 45) + screenShakeY,
						bokasiTexture,
						innerScale,
						innerScale,
						0.0f,
						afterImageAlpha << 24 | 0x000066FF
					);

					// 星の残像本体
					Novice::DrawSprite(
						(int)(afterImages[afterDrawIndex].x - 32) + screenShakeX,
						(int)(afterImages[afterDrawIndex].y - 32) + screenShakeY,
						hosiTexture,
						1.0f,
						1.0f,
						0.0f,
						afterImageAlpha << 24 | 0x00FFFFFF
					);
				}
				// ボスの残像
				else {

					DrawAfterImage(
						afterImages[afterDrawIndex].x + screenShakeX,
						afterImages[afterDrawIndex].y + screenShakeY,
						bossRadius,
						afterImages[afterDrawIndex].life,
						kAfterImageLife,
						0x000000FF
					);
				}
			}
		}

		// 仲間の弾の描画
		for (int allyBulletDrawIndex = 0; allyBulletDrawIndex < kMaxAllyBullets; allyBulletDrawIndex++) {

			if (allyBullets[allyBulletDrawIndex].isExist) {

				// 弾の後ろに伸びる光
				Novice::DrawLine(
					(int)(allyBullets[allyBulletDrawIndex].x - allyBullets[allyBulletDrawIndex].velocityX * 1.2f) + screenShakeX,
					(int)(allyBullets[allyBulletDrawIndex].y - allyBullets[allyBulletDrawIndex].velocityY * 1.2f) + screenShakeY,
					(int)allyBullets[allyBulletDrawIndex].x + screenShakeX,
					(int)allyBullets[allyBulletDrawIndex].y + screenShakeY,
					0x66AAFFFF
				);

				// 弾の本体
				Novice::DrawEllipse(
					(int)allyBullets[allyBulletDrawIndex].x + screenShakeX,
					(int)allyBullets[allyBulletDrawIndex].y + screenShakeY,
					7,
					7,
					0.0f,
					0x3366FFFF,
					kFillModeSolid
				);

				Novice::DrawEllipse(
					(int)allyBullets[allyBulletDrawIndex].x + screenShakeX,
					(int)allyBullets[allyBulletDrawIndex].y + screenShakeY,
					3,
					3,
					0.0f,
					WHITE,
					kFillModeSolid
				);
			}
		}

		// 仲間（青）の描画
		for (int allyDrawIndex = 0; allyDrawIndex < kMaxStageEnemies; allyDrawIndex++) {

			if (stageEnemies[allyDrawIndex].isExist && stageEnemies[allyDrawIndex].isAlly) {

				// ally.png で描画（DrawSpriteは左上基準なので、画像の半分ずらして中心に合わせる）
				const float kAllyDrawScale = 1.2f;   // 64×64 → 約77×77。大きさはここで調整
				Novice::DrawSprite(
					(int)(stageEnemies[allyDrawIndex].x - 32.0f * kAllyDrawScale) + screenShakeX,
					(int)(stageEnemies[allyDrawIndex].y - 32.0f * kAllyDrawScale) + screenShakeY,
					allyTexture,
					kAllyDrawScale,
					kAllyDrawScale,
					0.0f,
					0xFFFFFFFF
				);
			}
		}

		// 召喚された敵（赤）の描画
		for (int summonDrawIndex = 0; summonDrawIndex < kMaxSummons; summonDrawIndex++) {

			if (!summons[summonDrawIndex].isExist) {
				continue;
			}

			// 召喚された敵の描画（普段は bomb.png、自爆が近づくと explosion.png が膨らむ）
			int summonDrawX = (int)summons[summonDrawIndex].x + screenShakeX;
			int summonDrawY = (int)summons[summonDrawIndex].y + screenShakeY;

			if (summons[summonDrawIndex].life < kSummonInflateFrames) {

				// 爆発前：コマを進めながら、だんだん大きく膨らむ
				float inflateRatio = (float)(kSummonInflateFrames - summons[summonDrawIndex].life) / (float)kSummonInflateFrames;

				// ボム兵みたいに「赤 ↔ 通常」を点滅させる（だんだん速くなって、最後はずっと赤）
				int explosionElapsed = kSummonInflateFrames - summons[summonDrawIndex].life;
				int explosionBlinkInterval = (inflateRatio < 0.5f) ? 6 : 3;
				int explosionFrame = (explosionElapsed / explosionBlinkInterval) % kExplosionFrameCount;

				if (summons[summonDrawIndex].life < kSummonRedHoldFrames) {
					explosionFrame = 0;
				}

				float inflateScale = 1.0f + (kSummonInflateMaxScale - 1.0f) * inflateRatio;
				float explosionDrawSize = kSummonDrawSize * inflateScale;
				float explosionScale = explosionDrawSize / (float)kExplosionFrameWidth;

				Novice::DrawSpriteRect(
					summonDrawX - (int)(explosionDrawSize / 2.0f),
					summonDrawY - (int)(explosionDrawSize / 2.0f),
					explosionFrame * kExplosionFrameWidth,
					0,
					kExplosionFrameWidth,
					kExplosionFrameHeight,
					explsionTexture,
					((float)kExplosionFrameWidth / (float)(kExplosionFrameWidth * kExplosionFrameCount)) * explosionScale,
					explosionScale,
					0.0f,
					WHITE
				);
			}
			else {

				// ふだん：bomb.png をパラパラ動かす
				int bombFrame = ((300 - summons[summonDrawIndex].life) / kBombAnimeInterval) % kBombFrameCount;
				float bombScale = kSummonDrawSize / (float)kBombFrameWidth;

				Novice::DrawSpriteRect(
					summonDrawX - (int)(kSummonDrawSize / 2.0f),
					summonDrawY - (int)(kSummonDrawSize / 2.0f),
					bombFrame * kBombFrameWidth,
					0,
					kBombFrameWidth,
					kBombFrameHeight,
					bombTexture,
					((float)kBombFrameWidth / (float)(kBombFrameWidth * kBombFrameCount)) * bombScale,
					bombScale,
					0.0f,
					WHITE
				);
			}
		}

		// 青目の間は、プレイヤーを青いオーラで包む（プレイヤー本体より先に描く）
		if (isBlueEyeOpen && !isPlayerDead) {

			float blueAuraPulse = sinf((float)bg3Timer * 0.15f) * 5.0f;

			// 薄い丸を重ねて、中心ほど濃くする
			for (int blueAuraIndex = 0; blueAuraIndex < 6; blueAuraIndex++) {

				int blueAuraSize = (int)(60.0f - 6.0f * (float)blueAuraIndex + blueAuraPulse);

				Novice::DrawEllipse(
					(int)playerX + screenShakeX,
					(int)playerY + screenShakeY,
					blueAuraSize,
					blueAuraSize,
					0.0f,
					0x2266FF22,
					kFillModeSolid
				);
			}
		}

		// プレイヤーの描画（無敵の間は点滅する。やられたら消える）
		if (!isPlayerDead && (playerInvincibleTimer == 0 || (playerInvincibleTimer / 4) % 2 == 0)) {
			Novice::DrawSprite(
				(int)(playerX - 52) + screenShakeX,
				(int)(playerY - 50) + screenShakeY,
				bokasiTexture,
				0.15f,
				0.15f,
				0.0f,
				0x330033FF
			);

			Novice::DrawSprite(
				(int)(playerX - 32) + screenShakeX,
				(int)(playerY - 32) + screenShakeY,
				hosiTexture,
				1.0f,
				1.0f,
				0.0f,
				WHITE
			);
		}

		// 今の攻撃（弾 / レーザー）の目印：プレイヤーのまわりの輪と、頭の上のマーク
		// 弾 = 水色の丸、レーザー = 橙色の棒
		if (!isPlayerDead) {

			unsigned int attackModeRgb = (attackType == 1) ? 0x66DDFF00 : 0xFFAA2200;

			int attackMarkX = (int)playerX + screenShakeX;
			int attackMarkY = (int)playerY + screenShakeY;
			int attackRingSize = (int)playerRadius + 10;

			// 切り替えた直後は、輪が外へ広がりながら消える
			if (attackSwitchFlashTimer > 0) {

				int flashSize = attackRingSize + (20 - attackSwitchFlashTimer) * 3;
				unsigned int flashAlpha = (unsigned int)(attackSwitchFlashTimer * 12);

				Novice::DrawEllipse(attackMarkX, attackMarkY, flashSize, flashSize, 0.0f, attackModeRgb | flashAlpha, kFillModeWireFrame);
				Novice::DrawEllipse(attackMarkX, attackMarkY, attackRingSize, attackRingSize, 0.0f, attackModeRgb | 0x44, kFillModeSolid);
			}

			Novice::DrawEllipse(attackMarkX, attackMarkY, attackRingSize, attackRingSize, 0.0f, attackModeRgb | 0xCC, kFillModeWireFrame);

			// 頭の上のマーク
			int attackIconY = attackMarkY - (int)playerRadius - 34;

			if (attackType == 1) {
				Novice::DrawEllipse(attackMarkX, attackIconY, 11, 11, 0.0f, 0x66DDFF55, kFillModeSolid);
				Novice::DrawEllipse(attackMarkX, attackIconY, 7, 7, 0.0f, 0x66DDFFFF, kFillModeSolid);
				Novice::DrawEllipse(attackMarkX, attackIconY, 3, 3, 0.0f, 0xFFFFFFFF, kFillModeSolid);
			}
			else {
				Novice::DrawBox(attackMarkX - 20, attackIconY - 7, 40, 14, 0.0f, 0xFFAA2255, kFillModeSolid);
				Novice::DrawBox(attackMarkX - 16, attackIconY - 4, 32, 8, 0.0f, 0xFFAA22FF, kFillModeSolid);
				Novice::DrawBox(attackMarkX - 16, attackIconY - 1, 32, 2, 0.0f, 0xFFFFFFFF, kFillModeSolid);
			}
		}

		// 火花パーティクル描画
		for (int sparkDrawIndex = 0; sparkDrawIndex < kMaxSparks; sparkDrawIndex++) {

			if (sparks[sparkDrawIndex].isExist) {

				int size = 1 + sparks[sparkDrawIndex].life / 10;
				float size2 = 0.01f + (float)sparks[sparkDrawIndex].life / 2000.0f;

				// 火花の後ろにぼかしを描画
				Novice::DrawSprite(
					(int)(sparks[sparkDrawIndex].x - 4),
					(int)(sparks[sparkDrawIndex].y - 5),
					bokasiTexture,
					size2,
					size2,
					0.0f,
					0xFF663333
				);

				// 火花本体
				Novice::DrawBox(
					(int)sparks[sparkDrawIndex].x,
					(int)sparks[sparkDrawIndex].y,
					size,
					size,
					0.0f,
					0xFFFF00FF,
					kFillModeSolid
				);
			}
		}

		// プレイヤーが向いている方向の矢印（プレイヤーのすぐ外側に出す）
		const float kArrowBaseDistance = 6.0f;     // プレイヤーの縁から、矢印の根元までの距離
		const float kArrowLength = 22.0f;          // 矢印の長さ
		const float kArrowHalfWidth = 10.0f;       // 矢印の根元の幅（半分）

		float arrowDirX = cosf(playerAngle);
		float arrowDirY = sinf(playerAngle);
		float arrowBaseX = playerX + arrowDirX * (playerRadius + kArrowBaseDistance);
		float arrowBaseY = playerY + arrowDirY * (playerRadius + kArrowBaseDistance);

		Novice::DrawTriangle(
			(int)(arrowBaseX + arrowDirX * kArrowLength),
			(int)(arrowBaseY + arrowDirY * kArrowLength),
			(int)(arrowBaseX - arrowDirY * kArrowHalfWidth),
			(int)(arrowBaseY + arrowDirX * kArrowHalfWidth),
			(int)(arrowBaseX + arrowDirY * kArrowHalfWidth),
			(int)(arrowBaseY - arrowDirX * kArrowHalfWidth),
			WHITE,
			kFillModeSolid
		);

		// ==============================
// ボスのシールドゲージ
// ==============================

		int shieldBarX = 660;
		int shieldBarY = 60;
		int shieldBarWidth = 600;
		int shieldBarHeight = 24;

		// 背景
		Novice::DrawBox(
			shieldBarX,
			shieldBarY,
			shieldBarWidth,
			shieldBarHeight,
			0.0f,
			0x222222FF,
			kFillModeSolid
		);

		// シールドの残量
		float shieldRatio = (float)bossShield / (float)bossShieldMax;

		int currentShieldWidth = (int)(shieldBarWidth * shieldRatio);

		// 残量ゲージ
		if (bossShield > 0) {
			Novice::DrawBox(
				shieldBarX,
				shieldBarY,
				currentShieldWidth,
				shieldBarHeight,
				0.0f,
				// 0x00CCFFFF,
				(bossPhase == 3) ? 0xFFCC33FF : (bossPhase == 2) ? 0xFF66CCFF : 0x00CCFFFF,
				kFillModeSolid
			);
		}

		// 外枠
		Novice::DrawBox(
			shieldBarX,
			shieldBarY,
			shieldBarWidth,
			shieldBarHeight,
			0.0f,
			WHITE,
			kFillModeWireFrame
		);

		// 今の形態

		// バリアのゲージ（シールドのゲージの下に出す）
		if (bossBarrier > 0) {

			int barrierBarY = shieldBarY + 34;
			int barrierBarHeight = 14;

			Novice::DrawBox(shieldBarX, barrierBarY, shieldBarWidth, barrierBarHeight, 0.0f, 0x222222FF, kFillModeSolid);

			Novice::DrawBox(
				shieldBarX,
				barrierBarY,
				(int)(shieldBarWidth * (float)bossBarrier / (float)kBossBarrierMax),
				barrierBarHeight,
				0.0f,
				0x66CCFFFF,
				kFillModeSolid
			);

			Novice::DrawBox(shieldBarX, barrierBarY, shieldBarWidth, barrierBarHeight, 0.0f, WHITE, kFillModeWireFrame);

		}

		// ダメージの数字の描画（count0.png〜count9.png）
		for (int popupDrawIndex = 0; popupDrawIndex < kMaxDamagePopups; popupDrawIndex++) {

			if (!damagePopups[popupDrawIndex].isExist) {
				continue;
			}

			// 出た直後は少し大きく、終わりに近づくと薄くなる
			int popupAge = kDamagePopupLife - damagePopups[popupDrawIndex].life;
			float popupScale = kCountDrawScale * (1.0f + ((popupAge < 6) ? (float)(6 - popupAge) / 6.0f * 0.5f : 0.0f));
			unsigned int popupAlpha = 255;

			if (damagePopups[popupDrawIndex].life < 15) {
				popupAlpha = (unsigned int)(255.0f * (float)damagePopups[popupDrawIndex].life / 15.0f);
			}

			// 数字を1桁ずつ分ける
			int popupDigits[4] = {};
			int popupDigitCount = 0;
			int popupValue = damagePopups[popupDrawIndex].value;

			do {
				popupDigits[popupDigitCount] = popupValue % 10;
				popupValue /= 10;
				popupDigitCount++;
			} while (popupValue > 0 && popupDigitCount < 4);

			float popupStep = (float)kCountImageW * popupScale * kCountDigitSpacing;
			float popupTotalWidth = popupStep * (float)(popupDigitCount - 1) + (float)kCountImageW * popupScale;
			float popupLeft = damagePopups[popupDrawIndex].x - popupTotalWidth / 2.0f;
			float popupTop = damagePopups[popupDrawIndex].y - (float)kCountImageH * popupScale / 2.0f;

			// popupDigits は1の位から入っているので、左から描くときは逆順にする
			for (int popupDigitIndex = 0; popupDigitIndex < popupDigitCount; popupDigitIndex++) {

				Novice::DrawSprite(
					(int)(popupLeft + popupStep * (float)popupDigitIndex) + screenShakeX,
					(int)popupTop + screenShakeY,
					countTextures[popupDigits[popupDigitCount - 1 - popupDigitIndex]],
					popupScale,
					popupScale,
					0.0f,
					0xFFFFFF00 | popupAlpha
				);
			}
		}

		// 味方の数（左上）：「味方の数」の画像と、今いる召喚した仲間の数
		const int kAllyHudX = 20;
		const int kAllyHudY = 20;
		const float kAllyHudScale = 2.0f;                          // 「味方の数」の画像（128×32）の大きさ。大きくしたいときはここを変える
		const float kAllyHudDigitScale = kAllyHudScale * 0.5f;     // 数字画像（64×64）の大きさ。「味方の数」の画像と同じ高さになる
		const int kAllyHudDigitOffsetY = 20;                       // 数字だけ上下にずらす（プラスで下、マイナスで上）。文字と高さが合わないときに調整する

		Novice::DrawSprite(kAllyHudX, kAllyHudY, mojiTexture, kAllyHudScale, kAllyHudScale, 0.0f, 0xFFFFFFFF);

		int allyHudDigits[4] = {};
		int allyHudDigitCount = 0;
		int allyHudValue = countSummonedAllies();

		do {
			allyHudDigits[allyHudDigitCount] = allyHudValue % 10;
			allyHudValue /= 10;
			allyHudDigitCount++;
		} while (allyHudValue > 0 && allyHudDigitCount < 4);

		float allyHudStep = (float)kCountImageW * kAllyHudDigitScale * kCountDigitSpacing;

		// allyHudDigits は1の位から入っているので、左から描くときは逆順にする
		for (int allyHudDigitIndex = 0; allyHudDigitIndex < allyHudDigitCount; allyHudDigitIndex++) {

			Novice::DrawSprite(
				kAllyHudX + (int)((128.0f + 10.0f) * kAllyHudScale) + (int)(allyHudStep * (float)allyHudDigitIndex),
				kAllyHudY + kAllyHudDigitOffsetY,
				countTextures[allyHudDigits[allyHudDigitCount - 1 - allyHudDigitIndex]],
				kAllyHudDigitScale,
				kAllyHudDigitScale,
				0.0f,
				0xFFFFFFFF
			);
		}

		// 仲間が10体集まっても、一度も攻撃を切り替えていなかったら、味方の数の下に切り替えの案内を出す
		if (countSummonedAllies() >= 10 && !hasSwitchedAttack) {
			Novice::DrawSprite(kAllyHudX, kAllyHudY + (int)(32.0f * kAllyHudScale) + 10, laserHintTexture, kAllyHudScale, kAllyHudScale, 0.0f, 0xFFFFFFFF);
		}

		// プレイヤーのHP（右上）

		// 体力ゲージ：減ったぶんは、白い部分があとからゆっくり追いつく
		const int kHpBarX = 1480;
		const int kHpBarY = 30;
		const int kHpBarWidth = 390;
		const int kHpBarHeight = 40;

		if (playerHpShown > (float)playerHp) {
			playerHpShown -= 0.05f;

			if (playerHpShown < (float)playerHp) {
				playerHpShown = (float)playerHp;
			}
		}
		else {
			playerHpShown = (float)playerHp;
		}

		Novice::DrawBox(kHpBarX, kHpBarY, kHpBarWidth, kHpBarHeight, 0.0f, 0x331122FF, kFillModeSolid);
		Novice::DrawBox(kHpBarX, kHpBarY, (int)(kHpBarWidth * playerHpShown / (float)kPlayerMaxHp), kHpBarHeight, 0.0f, 0xFFFFFFFF, kFillModeSolid);
		Novice::DrawBox(kHpBarX, kHpBarY, kHpBarWidth * playerHp / kPlayerMaxHp, kHpBarHeight, 0.0f, 0xFF4466FF, kFillModeSolid);

		// 体力1つぶんごとの目盛り
		for (int hpTickIndex = 1; hpTickIndex < kPlayerMaxHp; hpTickIndex++) {
			int hpTickX = kHpBarX + kHpBarWidth * hpTickIndex / kPlayerMaxHp;
			Novice::DrawLine(hpTickX, kHpBarY, hpTickX, kHpBarY + kHpBarHeight, 0x331122FF);
		}

		Novice::DrawBox(kHpBarX, kHpBarY, kHpBarWidth, kHpBarHeight, 0.0f, 0xFFFFFFFF, kFillModeWireFrame);

		// 回復したとき、体力ゲージが緑に光る
		if (playerHealFlashTimer > 0) {
			Novice::DrawBox(kHpBarX, kHpBarY, kHpBarWidth, kHpBarHeight, 0.0f, 0x66FF8800 | (playerHealFlashTimer * 6), kFillModeSolid);
		}

		// 今の攻撃（弾 / レーザー）の表示：2つ並べて、使っているほうだけ明るく光る
		{
			const int kModeHudX = 1480;
			const int kModeHudY = 122;
			const int kModeHudW = 126;
			const int kModeHudH = 46;
			const int kModeHudGap = 8;

			for (int modeHudIndex = 1; modeHudIndex <= 2; modeHudIndex++) {

				int modeHudLeft = kModeHudX + (modeHudIndex - 1) * (kModeHudW + kModeHudGap);
				bool isModeActive = (attackType == modeHudIndex);
				unsigned int modeHudRgb = (modeHudIndex == 1) ? 0x66DDFF00 : 0xFFAA2200;
				int modeCenterX = modeHudLeft + kModeHudW / 2;
				int modeCenterY = kModeHudY + kModeHudH / 2;

				Novice::DrawBox(modeHudLeft, kModeHudY, kModeHudW, kModeHudH, 0.0f, 0x000000AA, kFillModeSolid);

				if (isModeActive) {
					Novice::DrawBox(modeHudLeft, kModeHudY, kModeHudW, kModeHudH, 0.0f, modeHudRgb | 0x55, kFillModeSolid);
				}

				Novice::DrawBox(modeHudLeft, kModeHudY, kModeHudW, kModeHudH, 0.0f, isModeActive ? (modeHudRgb | 0xFF) : 0xFFFFFF44, kFillModeWireFrame);

				unsigned int iconRgb = isModeActive ? modeHudRgb : 0x77777700;
				unsigned int iconAlpha = isModeActive ? 0xFF : 0x99;

				if (modeHudIndex == 1) {
					// 弾：丸と、うしろに伸びる残像
					Novice::DrawEllipse(modeCenterX - 26, modeCenterY, 4, 4, 0.0f, iconRgb | (iconAlpha / 3), kFillModeSolid);
					Novice::DrawEllipse(modeCenterX - 14, modeCenterY, 6, 6, 0.0f, iconRgb | (iconAlpha / 2), kFillModeSolid);
					Novice::DrawEllipse(modeCenterX + 4, modeCenterY, 9, 9, 0.0f, iconRgb | iconAlpha, kFillModeSolid);
					Novice::DrawEllipse(modeCenterX + 4, modeCenterY, 4, 4, 0.0f, 0xFFFFFF00 | iconAlpha, kFillModeSolid);
				}
				else {
					// レーザー：長い棒
					Novice::DrawBox(modeCenterX - 40, modeCenterY - 7, 80, 14, 0.0f, iconRgb | (iconAlpha / 3), kFillModeSolid);
					Novice::DrawBox(modeCenterX - 38, modeCenterY - 4, 76, 8, 0.0f, iconRgb | iconAlpha, kFillModeSolid);
					Novice::DrawBox(modeCenterX - 38, modeCenterY - 1, 76, 2, 0.0f, 0xFFFFFF00 | iconAlpha, kFillModeSolid);
				}
			}
		}

		// ダッシュのスタミナ（HPの下）。目盛りの1つぶんがダッシュ1回

		unsigned int staminaColor = 0x66DDFFFF;

		if (staminaFlashTimer > 0 && (staminaFlashTimer / 4) % 2 == 0) {
			staminaColor = 0xFF4444FF;
		}

		Novice::DrawBox(1480, 90, (int)(260.0f * stamina / kStaminaMax), 18, 0.0f, staminaColor, kFillModeSolid);
		Novice::DrawBox(1480, 90, 260, 18, 0.0f, 0xFFFFFFFF, kFillModeWireFrame);

		for (int staminaTickIndex = 1; staminaTickIndex < (int)(kStaminaMax / kDashStaminaCost); staminaTickIndex++) {

			int staminaTickX = 1480 + (int)(260.0f * (float)staminaTickIndex * kDashStaminaCost / kStaminaMax);
			Novice::DrawLine(staminaTickX, 90, staminaTickX, 108, 0xFFFFFF88);
		}

		// 第3形態を倒した最後の大爆発の白いフラッシュ
		if (bossDeathTimer >= kBossDeathSlowFrames && bossDeathTimer < kBossDeathSlowFrames + kBossDeathFlashFrames) {

			int flashAlpha = 255 * (kBossDeathSlowFrames + kBossDeathFlashFrames - bossDeathTimer) / kBossDeathFlashFrames;
			Novice::DrawBox(0, 0, 1920, 1180, 0.0f, 0xFFFFFF00 | (unsigned int)flashAlpha, kFillModeSolid);
		}

		// やられたとき
		if (isPlayerDead) {
			Novice::DrawBox(0, 0, 1920, 1180, 0.0f, 0x00000099, kFillModeSolid);

			// GAME OVERの文字（だんだん濃くなる。画像は640×128なので2倍にして真ん中に出す）
			const float kGameOverScale = 2.0f;
			int gameOverAlpha = playerDeadTimer * 255 / 30;

			if (gameOverAlpha > 255) {
				gameOverAlpha = 255;
			}

			Novice::DrawSprite(
				(int)((1920.0f - 640.0f * kGameOverScale) / 2.0f),
				(int)((1180.0f - 128.0f * kGameOverScale) / 2.0f),
				gameOverTexture,
				kGameOverScale,
				kGameOverScale,
				0.0f,
				0xFFFFFF00 | (unsigned int)gameOverAlpha
			);
		}

		///
		/// ↑描画処理ここまで
		///

		// フレームの終了
		Novice::EndFrame();

		// ESCキーが押されたらループを抜ける
		if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
			break;
		}
	}

	// ライブラリの終了
	Controller::StopVibration();
	Novice::Finalize();
	return 0;
}