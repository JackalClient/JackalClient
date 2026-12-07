#pragma once

/*
 *           ______  ______  __  __  ____             ______  ______  ______   ____     ____
 *   /'\_/`\/\  _  \/\__  _\/\ \/\ \/\  _`\   /'\_/`\/\  _  \/\__  _\/\__  _\ /\  _`\  /\  _`\
 *  /\      \ \ \L\ \/_/\ \/\ \ \_\ \ \ \L\_\/\      \ \ \L\ \/_/\ \/\/_/\ \/ \ \ \/\_\\ \,\L\_\
 *  \ \ \__\ \ \  __ \ \ \ \ \ \  _  \ \  _\L\ \ \__\ \ \  __ \ \ \ \   \ \ \  \ \ \/_/_\/_\__ \
 *   \ \ \_/\ \ \ \/\ \ \ \ \ \ \ \ \ \ \ \L\ \ \ \_/\ \ \ \/\ \ \ \ \   \_\ \__\ \ \L\ \ /\ \L\ \
 *    \ \_\\ \_\ \_\ \_\ \ \_\ \ \_\ \_\ \____/\ \_\\ \_\ \_\ \_\ \ \_\  /\_____\\ \____/ \ `\____\
 *     \/_/ \/_/\/_/\/_/  \/_/  \/_/\/_/\/___/  \/_/ \/_/\/_/\/_/  \/_/  \/_____/ \/___/   \/_____/
 *
 *
 */
// 数学库

#include <algorithm>
#include <climits>
#include <cmath>
#include <iomanip>
#include <limits>
#include <numeric>
#include <sstream>
#include <string>
#include <vector>

using std::string;
using std::stringstream;
using std::vector;

#define sqrt2	1.4142135623730951
#define fequ(f1, f2) (abs(f1-f2) < 0.001f)

#ifndef PI
#include <corecrt_math_defines.h>
#define PI M_PI
#endif

struct Point
{
	double x{ 0.0 };
	double y{ 0.0 };
};
struct Point3D
{
	double x{ 0.0 };
	double y{ 0.0 };
	double h{ 0.0 };
};

float AssessValueSmallStep(float x);


template<typename T>
inline T safe_divide(T numerator, T denominator, T fallback = 0)
{
	return (denominator == 0) ? fallback : numerator / denominator;
}

float Triangle(float t);

template <typename _T>
constexpr _T WMAPI pow2(const _T& x)
{
	return (x * x);
}

RECT WMAPI MakeRect(double left, double top, double right, double bottom);

// 计算逆时针旋转后的点坐标
Point RotatedPoint(double x, double y, double theta);

//
//// 计算逆时针旋转后的矩形四个顶点坐标
//tuple<Point, Point, Point, Point> RotatedRectangle(double ox, double oy, double w, double h, double theta)
//{
//	// 计算矩形四个顶点相对于中心点的坐标
//	double halfWidth = w / 2.0;
//	double halfHeight = h / 2.0;
//
//	// 计算旋转后的四个顶点坐标
//	Point topLeft = RotatedPoint(-halfWidth, halfHeight, theta);
//	Point topRight = RotatedPoint(halfWidth, halfHeight, theta);
//	Point bottomLeft = RotatedPoint(-halfWidth, -halfHeight, theta);
//	Point bottomRight = RotatedPoint(halfWidth, -halfHeight, theta);
//
//	topLeft.x += ox;
//	topLeft.y += oy;
//	topRight.x += ox;
//	topRight.y += oy;
//	bottomLeft.x += ox;
//	bottomLeft.y += oy;
//	bottomRight.x += ox;
//	bottomRight.y += oy;
//
//	return make_tuple(topLeft, topRight, bottomLeft, bottomRight);
//}

template <typename _T>
constexpr _T WMAPI ClampA(_T& val, _T min = 0, _T max = 2147483647) {	//限定范围
	if (val < min) val = min;
	else if (val > max) val = max;
	return val;
}
template <typename _T>
constexpr _T WMAPI Clamp(_T val, _T min = 0, _T max = 2147483647) {	//限定范围
	if (val < min) val = min;
	else if (val > max) val = max;
	return val;
}
constexpr int WMAPI ClampByte(int b)
{
	return Clamp(b, 0, 255);
}
template <typename _T>
inline auto WMAPI MapValue(_T val, _T prev_min, _T prev_max, _T cur_min, _T cur_max)
{
	return cur_min + (cur_max - cur_min) * (val - prev_min) / double(prev_max - prev_min);
}
template <typename _T>
inline void WMAPI MapValueA(_T& val, _T prev_min, _T prev_max, _T cur_min, _T cur_max)
{
	val = cur_min + (cur_max - cur_min) * (val - prev_min) / double(prev_max - prev_min);
}
// 模板函数：计算正弦值并将其映射到指定范围
template <typename T>
inline auto SinValue(T minValue, T maxValue, clock_t periodTime = 2000L, float phase0 = 0.0f) {
	// 获取当前时间
	clock_t currentTime = clock();

	// 计算周期内的时间
	double normalizedTime = static_cast<double>(currentTime % periodTime) / periodTime;

	// 应用相位，计算正弦值并将其映射到[0, 1]
	double sinValue = 0.5 * (1.0 + sin(2.0 * PI * (normalizedTime + phase0)));

	// 将正弦值映射到[minValue, maxValue]
	return minValue + static_cast<T>((maxValue - minValue) * sinValue);
}

// 返回三角脉冲函数在特定时刻 t 的值
double TriangularPulse(double t, double period, double Amp = 1.0);

template <typename _T>
constexpr double WMAPI Lerp(_T startValue, _T endValue, double rate)
{
	if (fequ(rate, 0.0))
		return startValue;
	if (fequ(rate, 1.0))
		return endValue;
	return startValue + (endValue - startValue) * rate;
}
template <typename _T>
constexpr double WMAPI LerpRadian(_T startAngle, _T endAngle, double rate)
{
	while (endAngle - startAngle > PI + 0.1)
		endAngle -= PI * 2.0;
	while (endAngle - startAngle < -PI - 0.1)
		endAngle += PI * 2.0;
	return Lerp(startAngle, endAngle, rate);
}

float AngleDelta(float from, float to);


//template <typename _T>
//constexpr double WMAPI DestRadian(_T dstOriginal, _T startAngle)
//{
//	while (dstOriginal - startAngle > PI + 0.1)
//		dstOriginal -= PI * 2.0;
//	while (dstOriginal - startAngle < -PI - 0.1)
//		dstOriginal += PI * 2.0;
//	return dstOriginal;
//}
template <typename T>
constexpr double DestRadian(T dstOriginal, T startAngle) {
	constexpr double TwoPi = 2.0 * PI; // 定义2π的值

	// 计算起始角和终止角的差值
	double diff = dstOriginal - startAngle;

	// 将差值调整到范围 [-π, π]
	diff = fmod(diff + PI, TwoPi) - PI;

	// 计算处理后的终止角
	double result = startAngle + diff;

	return result;
}
inline double WMAPI EaseInExpo(double _x)
{
	return fequ(_x, 0.0f) ? 0.0 : pow(2.0, 10.0 * _x - 10.0);
}

double EaseInOutSine(double _x);

double EaseInOutBack(double _x);

inline double WMAPI EaseOutCubic(double _x)
{
	return 1 - pow(1 - _x, 3);
}


double WMAPI EaseOutBack(double x);

double EaseInOutElastic(double _x);

double WMAPI EaseOutBounce(double _x);

double WMAPI EaseInQuad(double _x);

double EaseInOutBounce(double _x);

double EaseInOutExpo(double _x);


float ExpSmoothing(float cur, float target, float sharpness, float dt);


inline long WMAPI RandomRange(auto Min = 0, auto Max = 32767, bool rchMin = true, bool rchMax = true) {
	//随机数值区间
	if (Max - Min == 0)
		return Min;

	//a = random(Max);
	//long a = rand();

	static random_device rd;  // 硬件熵源
	static mt19937 gen(rd()); // 梅森旋转引擎

	// 处理不同的区间类型
	if (rchMin && rchMax) {     // [Min, Max]
		uniform_int_distribution<long> dist(Min, Max);
		return dist(gen);
	}
	else if (rchMin && !rchMax) { // [Min, Max)
		uniform_int_distribution<long> dist(Min, Max - 1);
		return dist(gen);
	}
	else if (!rchMin && rchMax) { // (Min, Max]
		uniform_int_distribution<long> dist(Min + 1, Max);
		return dist(gen);
	}
	else {                        // (Min, Max)
		uniform_int_distribution<long> dist(Min + 1, Max - 1);
		return dist(gen);
	}


	//g_debug_string = "rr=" + str(a);
	//g_lastDebugStr = clock();

	//if (rchMin && rchMax)	//[a,b]
	//	return (a % (Max - Min + 1)) + Min;
	//else if (rchMin && !rchMax)		//[a,b)
	//	return (a % (Max - Min)) + Min;
	//else if (!rchMin && rchMax)		//(a,b]
	//	return (a % (Max - Min)) + Min + 1;
	//else							//(a,b)
	//	return (a % (Max - Min - 1)) + Min + 1;
}
double WMAPI RandomRangeDouble(double _min, double _max,	//min,max
	bool rchMin = true, bool rchMax = true,	//开/闭 
	UINT uPrec = 2	//精度（位数） 
);

template<typename _T>
inline _T WMAPI Choice(initializer_list<_T> choices) {
	vector<_T> vec(choices);
	return vec[RandomRange(0, vec.size() - 1, true, true)];
}
template<typename _T>
inline _T WMAPI Choice(const vector<_T>& choices_vector) {
	return choices_vector[RandomRange(0, choices_vector.size() - 1, true, true)];
}
template<typename _T>
inline _T& WMAPI ChoiceRef(vector<_T>& choices_vector) {
	return choices_vector[RandomRange(0, choices_vector.size() - 1, true, true)];
}

template <typename _T>
inline void WMAPI random_shuffle(vector<_T>& vec) {
	random_device rd;
	mt19937 g(rd());

	shuffle(vec.begin(), vec.end(), g);
}

template<typename _T>
inline bool WMAPI Percent(_T prob) {
	return (RandomRange(0, 100, true, false) < prob);
}
template<typename _T>
inline bool WMAPI Permille(_T prob) {	//千分数
	return (RandomRange(0, 1000, true, false) < prob);
}
inline bool WMAPI Decision(float prob)
{
	return Percent(prob * 100.0f);
}
inline bool WMAPI FractionProb(auto denominator, int numerator = 1)
{
	return Percent(100.0 * numerator / double(denominator));
}

void GenerateShakeOffset(int& offset_x, int& offset_y);


// 函数：生成正态分布随机数
double GenerateNormalRandom(double mean, double stddev);



typedef USHORT DIR, * PDIR;	//方向
#define DIR2	DIR
#define DIR4	DIR
#define DIR8	DIR
#define PDIR2	PDIR
#define PDIR4	PDIR
#define PDIR8	PDIR

#define NO_DIR 0x00
#define DIR_UP 0x01
#define DIR_FIRST DIR_UP
#define DIR_RIGHTUP 0x02
#define DIR_RIGHT 0x03
#define DIR_RIGHTDOWN 0x04
#define DIR_DOWN 0x05
#define DIR_LEFTDOWN 0x06
#define DIR_LEFT 0x07
#define DIR_LEFTUP 0x08
#define DIR_LAST DIR_LEFTUP

#define VERT	0x01
#define HORIZ	0x03


const vector<string> dir_names
{
	"none", "up", "rightup", "right", "rightdown", "down", "leftdown", "left", "leftup",
};
DIR ParseDir(const string& s);

string GetDirName(DIR dir);


DIR OppoDir(DIR dir);


void DirOffsetPos(double& x, double& y, DIR dir, double offset = 10.0);


DIR RandomDir(void);


double StdRadian(double rad);

double OppoRadian(double rad);

double GetDirRadianForDraw(DIR dir);

double GetDirRadian(DIR dir);

double RadianDiff(double rad_1, double rad_2);

bool LeftTheta(double radian);

bool RightTheta(double radian);

bool DownTheta(double radian);

bool UpTheta(double radian);

double RandomTheta();


bool IsVertDir(DIR dir);

bool IsHorizDir(DIR dir);

bool IsBentDir(DIR dir);

double RadToDeg(double radian);

double DegToRad(double degrees);


DIR GetNearestEdgeDirection(float xr, float yr, bool randomWhenUnsure = false);


bool InRect(const RECT& rt, int x, int y);

double Distance(double x1, double y1, double x2, double y2);

double Distance(double x1, double y1, double h1, double x2, double y2, double h2);

bool InDistance(double x0, double y0, double x, double y, double dist);

float DistPointRectSq(float px, float py, float rx, float ry, float rw, float rh);

bool OnComplexPlane(double x, double y);


namespace jc_calc_math {
	inline string TrimCalcText(const string& s)
	{
		auto start = find_if_not(s.begin(), s.end(), [](unsigned char c) { return isspace(c); });
		auto end = find_if_not(s.rbegin(), s.rend(), [](unsigned char c) { return isspace(c); }).base();
		return start >= end ? string() : string(start, end);
	}

	inline string LowerCalcText(string s)
	{
		for (char& c : s) c = (char)tolower((unsigned char)c);
		return s;
	}

	inline bool ParseCalcDouble(const string& raw, double& out)
	{
		string s = TrimCalcText(raw);
		if (s.empty()) return false;

		size_t pos = 0;
		try {
			out = stod(s, &pos);
		}
		catch (...) {
			return false;
		}
		return pos == s.size() && isfinite(out);
	}

	inline bool ParseCalcInteger(const string& raw, long long& out)
	{
		double v = 0.0;
		if (!ParseCalcDouble(raw, v)) return false;
		double rounded = round(v);
		if (fabs(v - rounded) > 1e-9) return false;
		if (rounded < (double)LLONG_MIN || rounded > (double)LLONG_MAX) return false;
		out = (long long)rounded;
		return true;
	}

	inline vector<string> SplitCalcArgs(const string& body)
	{
		vector<string> args;
		size_t start = 0;
		for (size_t i = 0; i <= body.size(); ++i) {
			if (i == body.size() || body[i] == ',') {
				args.push_back(TrimCalcText(body.substr(start, i - start)));
				start = i + 1;
			}
		}
		return args;
	}

	inline bool ParseCalcDoubles(const string& body, vector<double>& out)
	{
		out.clear();
		for (const string& arg : SplitCalcArgs(body)) {
			double v = 0.0;
			if (!ParseCalcDouble(arg, v)) return false;
			out.push_back(v);
		}
		return !out.empty();
	}

	inline bool ParseCalcIntegers(const string& body, vector<long long>& out)
	{
		out.clear();
		for (const string& arg : SplitCalcArgs(body)) {
			long long v = 0;
			if (!ParseCalcInteger(arg, v)) return false;
			out.push_back(v);
		}
		return !out.empty();
	}

	inline string CalcNumberToString(double v)
	{
		if (!isfinite(v)) return string();
		ostringstream oss;
		oss << setprecision(17) << v;
		return oss.str();
	}

	inline long long CalcGcd(long long a, long long b)
	{
		a = llabs(a);
		b = llabs(b);
		while (b != 0) {
			long long t = a % b;
			a = b;
			b = t;
		}
		return a;
	}

	inline bool CalcIsPrime(long long n)
	{
		if (n < 2) return false;
		if (n % 2 == 0) return n == 2;
		for (long long d = 3; d <= n / d; d += 2) {
			if (n % d == 0) return false;
		}
		return true;
	}

	inline long long CalcSmallestFactor(long long n)
	{
		n = llabs(n);
		if (n < 2) return n;
		if (n % 2 == 0) return 2;
		for (long long d = 3; d <= n / d; d += 2) {
			if (n % d == 0) return d;
		}
		return n;
	}

	inline double CalcPercentile(vector<double> values, double p)
	{
		if (p > 1.0) p /= 100.0;
		if (p < 0.0 || p > 1.0 || values.empty()) return numeric_limits<double>::quiet_NaN();
		sort(values.begin(), values.end());
		double idx = p * (double)(values.size() - 1);
		size_t lo = (size_t)floor(idx);
		size_t hi = (size_t)ceil(idx);
		if (lo == hi) return values[lo];
		return values[lo] + (values[hi] - values[lo]) * (idx - lo);
	}

	inline bool EvaluateCalcFunction(const string& name, const string& body, string& replacement)
	{
		vector<double> nums;
		vector<long long> ints;
		double value = 0.0;

		if (name == "avg" || name == "mean") {
			if (!ParseCalcDoubles(body, nums)) return false;
			value = accumulate(nums.begin(), nums.end(), 0.0) / (double)nums.size();
		}
		else if (name == "median") {
			if (!ParseCalcDoubles(body, nums)) return false;
			sort(nums.begin(), nums.end());
			size_t n = nums.size();
			value = (n % 2) ? nums[n / 2] : (nums[n / 2 - 1] + nums[n / 2]) / 2.0;
		}
		else if (name == "mode") {
			if (!ParseCalcDoubles(body, nums)) return false;
			sort(nums.begin(), nums.end());
			value = nums[0];
			size_t best = 1, run = 1;
			for (size_t i = 1; i <= nums.size(); ++i) {
				if (i < nums.size() && fabs(nums[i] - nums[i - 1]) < 1e-12) {
					++run;
				}
				else {
					if (run > best) {
						best = run;
						value = nums[i - 1];
					}
					run = 1;
				}
			}
		}
		else if (name == "min" || name == "max") {
			if (!ParseCalcDoubles(body, nums)) return false;
			value = nums[0];
			for (double v : nums) {
				if ((name == "min" && v < value) || (name == "max" && v > value)) value = v;
			}
		}
		else if (name == "range") {
			if (!ParseCalcDoubles(body, nums)) return false;
			double lo = nums[0], hi = nums[0];
			for (double v : nums) {
				if (v < lo) lo = v;
				if (v > hi) hi = v;
			}
			value = hi - lo;
		}
		else if (name == "sum" || name == "prod") {
			if (!ParseCalcDoubles(body, nums)) return false;
			value = (name == "sum") ? 0.0 : 1.0;
			for (double v : nums) value = (name == "sum") ? value + v : value * v;
		}
		else if (name == "var" || name == "svar" || name == "std" || name == "sstd") {
			if (!ParseCalcDoubles(body, nums)) return false;
			if ((name == "svar" || name == "sstd") && nums.size() < 2) return false;
			double avg = accumulate(nums.begin(), nums.end(), 0.0) / (double)nums.size();
			double ss = 0.0;
			for (double v : nums) ss += (v - avg) * (v - avg);
			double denom = (name == "svar" || name == "sstd") ? (double)(nums.size() - 1) : (double)nums.size();
			value = ss / denom;
			if (name == "std" || name == "sstd") value = sqrt(value);
		}
		else if (name == "pct" || name == "quartile") {
			auto args = SplitCalcArgs(body);
			if (args.size() < 2) return false;
			double first = 0.0;
			if (!ParseCalcDouble(args[0], first)) return false;
			string rest;
			for (size_t i = 1; i < args.size(); ++i) {
				if (i > 1) rest += ",";
				rest += args[i];
			}
			if (!ParseCalcDoubles(rest, nums)) return false;
			value = (name == "pct") ? CalcPercentile(nums, first) : CalcPercentile(nums, first / 4.0);
		}
		else if (name == "gmean" || name == "hmean") {
			if (!ParseCalcDoubles(body, nums)) return false;
			if (name == "gmean") {
				double logSum = 0.0;
				for (double v : nums) {
					if (v <= 0.0) return false;
					logSum += log(v);
				}
				value = exp(logSum / (double)nums.size());
			}
			else {
				double denom = 0.0;
				for (double v : nums) {
					if (v == 0.0) return false;
					denom += 1.0 / v;
				}
				value = (double)nums.size() / denom;
			}
		}
		else if (name == "corr" || name == "cov" || name == "linreg") {
			if (!ParseCalcDoubles(body, nums) || nums.size() < 4 || nums.size() % 2 != 0) return false;
			size_t n = nums.size() / 2;
			double sx = 0.0, sy = 0.0;
			for (size_t i = 0; i < nums.size(); i += 2) {
				sx += nums[i];
				sy += nums[i + 1];
			}
			double mean_x = sx / (double)n, mean_y = sy / (double)n;
			double sxx = 0.0, syy = 0.0, sxy = 0.0;
			for (size_t i = 0; i < nums.size(); i += 2) {
				double dx = nums[i] - mean_x;
				double dy = nums[i + 1] - mean_y;
				sxx += dx * dx;
				syy += dy * dy;
				sxy += dx * dy;
			}
			if (name == "cov") value = sxy / (double)n;
			else if (name == "corr") {
				if (sxx == 0.0 || syy == 0.0) return false;
				value = sxy / sqrt(sxx * syy);
			}
			else {
				if (sxx == 0.0) return false;
				value = sxy / sxx;
			}
		}
		else if (name == "gcd" || name == "lcm") {
			if (!ParseCalcIntegers(body, ints)) return false;
			long long acc = llabs(ints[0]);
			for (size_t i = 1; i < ints.size(); ++i) {
				long long b = llabs(ints[i]);
				long long g = CalcGcd(acc, b);
				acc = (name == "gcd") ? g : (g == 0 ? 0 : llabs((acc / g) * b));
			}
			value = (double)acc;
		}
		else if (name == "prime" || name == "factor") {
			if (!ParseCalcIntegers(body, ints) || ints.size() != 1) return false;
			value = (name == "prime") ? (CalcIsPrime(ints[0]) ? 1.0 : 0.0) : (double)CalcSmallestFactor(ints[0]);
		}
		else if (name == "fact" || name == "perm" || name == "comb") {
			if (!ParseCalcIntegers(body, ints)) return false;
			auto factorial = [](long long n) -> double {
				if (n < 0) return numeric_limits<double>::quiet_NaN();
				double r = 1.0;
				for (long long i = 2; i <= n; ++i) r *= (double)i;
				return r;
			};
			if (name == "fact") {
				if (ints.size() != 1) return false;
				value = factorial(ints[0]);
			}
			else {
				if (ints.size() != 2 || ints[0] < 0 || ints[1] < 0 || ints[1] > ints[0]) return false;
				value = 1.0;
				for (long long i = 0; i < ints[1]; ++i) value *= (double)(ints[0] - i);
				if (name == "comb") value /= factorial(ints[1]);
			}
		}
		else {
			return false;
		}

		replacement = CalcNumberToString(value);
		return !replacement.empty();
	}

	inline bool IsCalcIdentifierChar(char c)
	{
		return isalnum((unsigned char)c) || c == '_';
	}

	inline bool FindMatchingCalcParen(const string& expr, size_t openPos, size_t& closePos)
	{
		int depth = 0;
		for (size_t i = openPos; i < expr.size(); ++i) {
			if (expr[i] == '(') ++depth;
			else if (expr[i] == ')') {
				--depth;
				if (depth == 0) {
					closePos = i;
					return true;
				}
			}
		}
		return false;
	}
}

inline string PreEvaluatePowerShellCalcFunctions(const string& expr)
{
	static const vector<string> names = {
		"avg", "median", "mode", "min", "max", "range", "sum", "prod",
		"var", "svar", "std", "sstd", "pct", "quartile", "gmean", "hmean",
		"corr", "cov", "linreg", "gcd", "lcm", "prime", "factor",
		"fact", "perm", "comb"
	};

	string result = expr;
	for (int pass = 0; pass < 64; ++pass) {
		bool changed = false;
		for (size_t i = 0; i < result.size(); ++i) {
			if (!isalpha((unsigned char)result[i])) continue;
			size_t nameStart = i;
			while (i < result.size() && jc_calc_math::IsCalcIdentifierChar(result[i])) ++i;
			string name = jc_calc_math::LowerCalcText(result.substr(nameStart, i - nameStart));
			if (find(names.begin(), names.end(), name) == names.end()) {
				--i;
				continue;
			}

			size_t openPos = i;
			while (openPos < result.size() && isspace((unsigned char)result[openPos])) ++openPos;
			if (openPos >= result.size() || result[openPos] != '(') {
				i = openPos;
				continue;
			}

			size_t closePos = 0;
			if (!jc_calc_math::FindMatchingCalcParen(result, openPos, closePos)) continue;
			string body = result.substr(openPos + 1, closePos - openPos - 1);
			string replacement;
			if (!jc_calc_math::EvaluateCalcFunction(name, body, replacement)) {
				i = openPos;
				continue;
			}

			result.replace(nameStart, closePos - nameStart + 1, replacement);
			changed = true;
			break;
		}
		if (!changed) break;
	}
	return result;
}

namespace jc_calc_math {
	class LocalCalcParser {
	public:
		explicit LocalCalcParser(const string& expr)
			: s(expr), pos(0), unsupported(false), syntaxError(false)
		{
		}

		bool Parse(double& out)
		{
			out = ParseExpression();
			SkipSpaces();
			return !unsupported && !syntaxError && pos == s.size() && isfinite(out);
		}

		bool IsUnsupported() const
		{
			return unsupported;
		}

	private:
		const string& s;
		size_t pos;
		bool unsupported;
		bool syntaxError;

		void SkipSpaces()
		{
			while (pos < s.size() && isspace((unsigned char)s[pos])) ++pos;
		}

		bool Match(char c)
		{
			SkipSpaces();
			if (pos < s.size() && s[pos] == c) {
				++pos;
				return true;
			}
			return false;
		}

		bool MatchPower()
		{
			SkipSpaces();
			if (pos < s.size() && s[pos] == '^') {
				++pos;
				return true;
			}
			if (pos + 1 < s.size() && s[pos] == '*' && s[pos + 1] == '*') {
				pos += 2;
				return true;
			}
			return false;
		}

		double ParseExpression()
		{
			double v = ParseTerm();
			for (;;) {
				if (Match('+')) {
					v += ParseTerm();
				}
				else if (Match('-')) {
					v -= ParseTerm();
				}
				else {
					break;
				}
			}
			return v;
		}

		double ParseTerm()
		{
			double v = ParsePower();
			for (;;) {
				if (Match('*')) {
					v *= ParsePower();
				}
				else if (Match('/')) {
					double rhs = ParsePower();
					if (rhs == 0.0) syntaxError = true;
					else v /= rhs;
				}
				else if (Match('%')) {
					double rhs = ParsePower();
					if (rhs == 0.0) syntaxError = true;
					else v = fmod(v, rhs);
				}
				else {
					break;
				}
			}
			return v;
		}

		double ParsePower()
		{
			double v = ParseUnary();
			if (MatchPower()) {
				double rhs = ParsePower();
				v = pow(v, rhs);
			}
			return v;
		}

		double ParseUnary()
		{
			if (Match('+')) return ParseUnary();
			if (Match('-')) return -ParseUnary();
			return ParsePrimary();
		}

		double ParsePrimary()
		{
			SkipSpaces();
			if (pos >= s.size()) {
				syntaxError = true;
				return 0.0;
			}

			if (Match('(')) {
				double v = ParseExpression();
				if (!Match(')')) syntaxError = true;
				return v;
			}

			if (isdigit((unsigned char)s[pos]) || s[pos] == '.') {
				return ParseNumber();
			}

			if (isalpha((unsigned char)s[pos]) || s[pos] == '_') {
				return ParseIdentifier();
			}

			syntaxError = true;
			return 0.0;
		}

		double ParseNumber()
		{
			size_t start = pos;
			bool sawExp = false;
			while (pos < s.size()) {
				char c = s[pos];
				if (isdigit((unsigned char)c) || c == '.') {
					++pos;
				}
				else if ((c == 'e' || c == 'E') && !sawExp) {
					sawExp = true;
					++pos;
					if (pos < s.size() && (s[pos] == '+' || s[pos] == '-')) ++pos;
				}
				else {
					break;
				}
			}

			try {
				size_t used = 0;
				double v = stod(s.substr(start, pos - start), &used);
				if (used != pos - start) syntaxError = true;
				return v;
			}
			catch (...) {
				syntaxError = true;
				return 0.0;
			}
		}

		double ParseIdentifier()
		{
			size_t start = pos;
			while (pos < s.size() && IsCalcIdentifierChar(s[pos])) ++pos;
			string name = LowerCalcText(s.substr(start, pos - start));

			if (name == "pi") return 3.14159265358979323846;
			if (name == "e") return 2.71828182845904523536;

			if (!Match('(')) {
				unsupported = true;
				return 0.0;
			}

			vector<double> args;
			if (!Match(')')) {
				for (;;) {
					args.push_back(ParseExpression());
					if (Match(')')) break;
					if (!Match(',')) {
						syntaxError = true;
						break;
					}
				}
			}

			return ApplyFunction(name, args);
		}

		double ApplyFunction(const string& name, const vector<double>& args)
		{
			auto Need = [&](size_t n) -> bool {
				if (args.size() != n) {
					syntaxError = true;
					return false;
				}
				return true;
			};

			if (name == "sin" && Need(1)) return sin(args[0]);
			if (name == "cos" && Need(1)) return cos(args[0]);
			if (name == "tan" && Need(1)) return tan(args[0]);
			if ((name == "asin" || name == "arcsin") && Need(1)) return asin(args[0]);
			if ((name == "acos" || name == "arccos") && Need(1)) return acos(args[0]);
			if ((name == "atan" || name == "arctan") && Need(1)) return atan(args[0]);
			if ((name == "sinh" || name == "sh") && Need(1)) return sinh(args[0]);
			if ((name == "cosh" || name == "ch") && Need(1)) return cosh(args[0]);
			if (name == "tanh" && Need(1)) return tanh(args[0]);
			if (name == "exp" && Need(1)) return exp(args[0]);
			if (name == "sqrt" && Need(1)) return sqrt(args[0]);
			if (name == "abs" && Need(1)) return fabs(args[0]);
			if (name == "sign" && Need(1)) return args[0] > 0.0 ? 1.0 : (args[0] < 0.0 ? -1.0 : 0.0);
			if (name == "ceil" && Need(1)) return ceil(args[0]);
			if (name == "floor" && Need(1)) return floor(args[0]);
			if (name == "round" && Need(1)) return round(args[0]);
			if (name == "trunc" && Need(1)) return trunc(args[0]);
			if (name == "ln" && Need(1)) return log(args[0]);
			if ((name == "lg" || name == "log10") && Need(1)) return log10(args[0]);
			if (name == "rad" && Need(1)) return args[0] * (3.14159265358979323846 / 180.0);
			if (name == "deg" && Need(1)) return args[0] * (180.0 / 3.14159265358979323846);
			if (name == "pow" && Need(2)) return pow(args[0], args[1]);
			if (name == "log" && Need(2)) return log(args[0]) / log(args[1]);
			if ((name == "min" || name == "max") && !args.empty()) {
				double v = args[0];
				for (double arg : args) {
					if (name == "min") v = min(v, arg);
					else v = max(v, arg);
				}
				return v;
			}

			unsupported = true;
			return 0.0;
		}
	};

	inline bool TryEvaluateLocalCalcExpression(const string& rawExpr, string& result, bool& unsupported)
	{
		string expr = TrimCalcText(PreEvaluatePowerShellCalcFunctions(rawExpr));
		unsupported = false;
		if (expr.empty()) return false;

		LocalCalcParser parser(expr);
		double value = 0.0;
		if (!parser.Parse(value)) {
			unsupported = parser.IsUnsupported();
			return false;
		}

		result = CalcNumberToString(value);
		return !result.empty();
	}
}
//
//// 生成服从标准正态分布的随机数（均值为0，方差为1）
//double GenerateStandardNormalRandom() {
//	static bool hasSpare = false;
//	static double spare;
//
//	if (hasSpare) {
//		hasSpare = false;
//		return spare;
//	}
//
//	hasSpare = true;
//
//	double u, v, s;
//	do {
//		u = (rand() / ((double)RAND_MAX)) * 2.0 - 1.0;
//		v = (rand() / ((double)RAND_MAX)) * 2.0 - 1.0;
//		s = u * u + v * v;
//	} while (s >= 1.0 || s == 0.0);
//
//	s = sqrt(-2.0 * log(s) / s);
//	spare = v * s;
//	return u * s;
//}
//
//// 生成服从均值mean，方差variance的正态分布随机数
//double GenerateNormalRandom(double mean, double variance) {
//	// 生成标准正态分布随机数
//	double standardNormal = GenerateStandardNormalRandom();
//	// 将标准正态分布转换为目标分布
//	return mean + sqrt(variance) * standardNormal;
//}
