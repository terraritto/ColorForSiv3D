#pragma once
#include <Siv3D.hpp>

void WymanDisadvantage_01()
{
	Window::Resize({ 900,800 });
	Scene::SetBackground(Palette::White);

	Image image(Scene::Size(), Palette::White);
	DynamicTexture texture(image);

	auto LoadCIEData = [](const String& path, int rows, Array<double>* wave, Array<double>& X, Array<double>& Y, Array<double>& Z)
		{
			CSV csvData{ path };
			if (!csvData) { throw Error(U"Failed to load csv."); }

			while (true)
			{
				const double waveLength = Parse<double>(csvData[rows][0]);

				// 必要な範囲を絞る
				if (waveLength < 390) { rows++; continue; }
				if (685 < waveLength) { break; }

				// データの抽出
				if (wave) { wave->push_back(waveLength); }
				Float3 entry{ Parse<double>(csvData[rows][1]),Parse<double>(csvData[rows][2]), Parse<double>(csvData[rows][3]) };

				// XYZなので、そのまま突っ込む
				X.push_back(entry.x);
				Y.push_back(entry.y);
				Z.push_back(entry.z);

				rows++;
			}
		};

	auto CalculateMultiLobe = [](const Array<double>& wave, Array<double>& X, Array<double>& Y, Array<double>& Z)
		{
			auto CalcX = [](double wave)
				{
					double t1 = (wave - 442.0) * ((wave < 442.0) ? 0.0624 : 0.0374);
					double t2 = (wave - 599.8) * ((wave < 599.8) ? 0.0264 : 0.0323);
					double t3 = (wave - 501.1) * ((wave < 501.1) ? 0.0490 : 0.0382);
					double Term1 = 0.362 * Exp(-0.5 * t1 * t1);
					double Term2 = 1.056 * Exp(-0.5 * t2 * t2);
					double Term3 = 0.065 * Exp(-0.5 * t3 * t3);
					return Term1 + Term2 - Term3;
				};

			auto CalcY = [](double wave)
				{
					double t1 = (wave - 568.8) * ((wave < 568.8) ? 0.0213 : 0.0247);
					double t2 = (wave - 530.9) * ((wave < 530.9) ? 0.0613 : 0.0322);
					double Term1 = 0.821 * Exp(-0.5 * t1 * t1);
					double Term2 = 0.286 * Exp(-0.5 * t2 * t2);
					return Term1 + Term2;
				};

			auto CalcZ = [](double wave)
				{
					double t1 = (wave - 437.0) * ((wave < 437.0) ? 0.0845 : 0.0278);
					double t2 = (wave - 459.0) * ((wave < 459.0) ? 0.0385 : 0.0725);
					double Term1 = 1.217 * Exp(-0.5 * t1 * t1);
					double Term2 = 0.681 * Exp(-0.5 * t2 * t2);
					return Term1 + Term2;
				};

			for (const auto& v : wave)
			{
				X.push_back(CalcX(v));
				Y.push_back(CalcY(v));
				Z.push_back(CalcZ(v));
			}
		};

	// 波長
	Array<double> wavelengthes;

	// CIE1931
	Array<double> CIE1931_X;
	Array<double> CIE1931_Y;
	Array<double> CIE1931_Z;
	LoadCIEData(U"example/csv/ciexyz31.csv", 2, &wavelengthes, CIE1931_X, CIE1931_Y, CIE1931_Z);

	// CIE1931 MultiLobe
	Array<double> CIEMultiLobe_X;
	Array<double> CIEMultiLobe_Y;
	Array<double> CIEMultiLobe_Z;
	CalculateMultiLobe(wavelengthes, CIEMultiLobe_X, CIEMultiLobe_Y, CIEMultiLobe_Z);

	constexpr int offset = 20;

	auto sceneSize = Scene::Size();
	Vec2 sceneMin = Vec2{ offset,offset };
	Vec2 sceneMax = sceneSize - Vec2{ offset,offset };

	Vec2 X_BOUND = Vec2{ -0.05, 0.8 };
	Vec2 Y_BOUND = Vec2{ -0.05, 0.9 };

	const Font font{ FontMethod::SDF, 10 };

	Array<std::pair<Vec2, Vec2>> cachePoint(3);

	auto DrawLines = [&](const Array<double>& ValueX, const Array<double>& ValueY, const Array<double>& ValueZ, const ColorF& color, bool isFirst)
		{
			for (int i = 0; i < wavelengthes.size() - 1; i++)
			{
				int index = i + 1;
				const Vec3 valueCurrent{ ValueX[i], ValueY[i], ValueZ[i] };
				const Vec3 valueNext{ ValueX[index], ValueY[index], ValueZ[index] };

				const double currentSum = valueCurrent.dot(Vec3::One());
				const double nextSum = valueNext.dot(Vec3::One());

				const double current_R = ValueX[i] / currentSum, current_G = ValueY[i] / currentSum;
				const double next_R = ValueX[index] / nextSum, next_G = ValueY[index] / nextSum;

				const double offset = 10;

				// R-G空間でプロット
				Vec2 start;
				start.x = (current_R - X_BOUND.x) / (X_BOUND.y - X_BOUND.x);
				start.y = 1.0 - (current_G - Y_BOUND.x) / (Y_BOUND.y - Y_BOUND.x);
				start.x = Math::Lerp(sceneMin.x, sceneMax.x, start.x);
				start.y = Math::Lerp(sceneMin.y, sceneMax.y, start.y);

				Vec2 end;
				end.x = (next_R - X_BOUND.x) / (X_BOUND.y - X_BOUND.x);
				end.y = 1.0 - (next_G - Y_BOUND.x) / (Y_BOUND.y - Y_BOUND.x);
				end.x = Math::Lerp(sceneMin.x, sceneMax.x, end.x);
				end.y = Math::Lerp(sceneMin.y, sceneMax.y, end.y);

				Line{ start, end }.paint(image, 2, color);

				// 390nm,510nm,680nmをキャッシュしておく
				int wavelength = static_cast<int>(wavelengthes[i]);
				index = -1;
				switch (wavelength)
				{
				case 390: index = 0; break;
				case 510: index = 1; break;
				case 680: index = 2; break;
				}

				if (index >= 0)
				{
					if (isFirst)
					{
						font(Format(wavelengthes[i])).paintAt
						(image, start + Line{ start, end }.normal() * offset, Palette::Black);
						cachePoint[index].first = start;
					}
					else
					{
						cachePoint[index].second = start;
					}
				}
			}
		};

	auto DrawAxis = [&]()
		{
			// Y
			for (double v = 0.0; v < 1.0; v += 0.1)
			{
				double y = 1.0 - (v - Y_BOUND.x) / (Y_BOUND.y - Y_BOUND.x);
				Vec2 start{ 0, y };
				start.x = Math::Lerp(sceneMin.x, sceneMax.x, start.x);
				start.y = Math::Lerp(sceneMin.y, sceneMax.y, start.y);
				Vec2 end{ 1, y };
				end.x = Math::Lerp(sceneMin.x, sceneMax.x, end.x);
				end.y = Math::Lerp(sceneMin.y, sceneMax.y, end.y);

				Line{ start, end }.overwrite(image, Palette::Black);

			}

			// X
			for (double v = 0.0; v < 0.9; v += 0.1)
			{
				double x = (v - X_BOUND.x) / (X_BOUND.y - X_BOUND.x);
				Vec2 start{ x, 0 };
				start.x = Math::Lerp(sceneMin.x, sceneMax.x, start.x);
				start.y = Math::Lerp(sceneMin.y, sceneMax.y, start.y);
				Vec2 end{ x, 1 };
				end.x = Math::Lerp(sceneMin.x, sceneMax.x, end.x);
				end.y = Math::Lerp(sceneMin.y, sceneMax.y, end.y);

				Line{ start, end }.overwrite(image, Palette::Black);
			}
		};

	auto DrawCachePoints = [&]()
		{
			for (const auto& pointPair : cachePoint)
			{
				Line{ pointPair.first, pointPair.second }.paint(image, 2, Palette::Blue);
				Circle{ pointPair.first, 3 }.paint(image, Palette::Black);
				Circle{ pointPair.second, 3 }.paint(image, Palette::Deepskyblue);
			}
		};


	DrawAxis();
	DrawLines(CIE1931_X, CIE1931_Y, CIE1931_Z, Palette::Red, true);
	DrawLines(CIEMultiLobe_X, CIEMultiLobe_Y, CIEMultiLobe_Z, Palette::Green, false);
	DrawCachePoints();

	texture.fill(image);

	while (System::Update())
	{
		texture.draw();
	}
}
