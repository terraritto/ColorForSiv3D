#pragma once
#include <Siv3D.hpp>

void WymanDisadvantage_02()
{
	Window::Resize({ 1600,900 });
	Scene::SetBackground(Palette::White);

	auto LoadCIEData = [](const String& path, int rows, Array<double>* wave, Array<double>& X, Array<double>& Y, Array<double>& Z)
		{
			CSV csvData{ path };
			if (!csvData) { throw Error(U"Failed to load csv."); }

			while (true)
			{
				const double waveLength = Parse<double>(csvData[rows][0]);
				if (800 < waveLength) { break; }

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

	auto CalculateMultiLobe = [](Array<double>& waves, Array<double>& X, Array<double>& Y, Array<double>& Z)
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

			for (double wave = 300.0; wave <= 750.0; wave+=5.0)
			{
				waves.push_back(wave);
			}

			for (const auto& v : waves)
			{
				X.push_back(CalcX(v));
				Y.push_back(CalcY(v));
				Z.push_back(CalcZ(v));
			}
		};

	// 波長
	Array<double> wavelengthes;
	Array<double> CalcWavelengthes;

	// CIE1931
	Array<double> CIE1931_X;
	Array<double> CIE1931_Y;
	Array<double> CIE1931_Z;
	LoadCIEData(U"example/csv/ciexyz31.csv", 2, &wavelengthes, CIE1931_X, CIE1931_Y, CIE1931_Z);

	// CIE1931 MultiLobe
	Array<double> CIEMultiLobe_X;
	Array<double> CIEMultiLobe_Y;
	Array<double> CIEMultiLobe_Z;
	CalculateMultiLobe(CalcWavelengthes, CIEMultiLobe_X, CIEMultiLobe_Y, CIEMultiLobe_Z);

	auto minWave = Min(CalcWavelengthes.front(), wavelengthes.front());
	auto maxWave = Max(CalcWavelengthes.back(), wavelengthes.back());

	constexpr int offset = 15;

	auto sceneSize = Scene::Size();
	Vec2 sceneMin = Vec2{ offset,offset };
	Vec2 sceneMax = sceneSize - Vec2{ offset,offset };

	auto DrawValues = [&](const Array<double>& waves, const Array<double>& color_X, const Array<double>& color_Y, const Array<double>& color_Z, const ColorF& XColor, const ColorF& YColor)
		{
			auto minValue = 0.0;
			auto maxValue = 1.0;

			for (int i = 0; i < waves.size() - 1; i++)
			{
				int index = i + 1;
				const Vec3 valueCurrent{ color_X[i], color_Y[i], color_Z[i] };
				const Vec3 valueNext{ color_X[index], color_Y[index], color_Z[index] };

				const double currentSum = valueCurrent.dot(Vec3::One());
				const double nextSum = valueNext.dot(Vec3::One());

				const double current_R = color_X[i] / currentSum, current_G = color_Y[i] / currentSum;
				const double next_R = color_X[index] / nextSum, next_G = color_Y[index] / nextSum;

				// X描画
				Vec2 start{ (waves[i] - minWave) / (maxWave - minWave), 1.0 - (current_R - minValue) / (maxValue - minValue) };
				start.x = Math::Lerp(sceneMin.x, sceneMax.x, start.x);
				start.y = Math::Lerp(sceneMin.y, sceneMax.y, start.y);
				Vec2 end{ (waves[i + 1] - minWave) / (maxWave - minWave), 1.0 - (next_R - minValue) / (maxValue - minValue) };
				end.x = Math::Lerp(sceneMin.x, sceneMax.x, end.x);
				end.y = Math::Lerp(sceneMin.y, sceneMax.y, end.y);

				Line{ start, end }.draw(XColor);

				// Y描画
				start = { (waves[i] - minWave) / (maxWave - minWave), 1.0 - (current_G - minValue) / (maxValue - minValue) };
				start.x = Math::Lerp(sceneMin.x, sceneMax.x, start.x);
				start.y = Math::Lerp(sceneMin.y, sceneMax.y, start.y);
				end = { (waves[i + 1] - minWave) / (maxWave - minWave), 1.0 - (next_G - minValue) / (maxValue - minValue) };
				end.x = Math::Lerp(sceneMin.x, sceneMax.x, end.x);
				end.y = Math::Lerp(sceneMin.y, sceneMax.y, end.y);

				Line{ start, end }.draw(YColor);
			}
		};

	while (System::Update())
	{
		// CIE1931
		DrawValues(wavelengthes, CIE1931_X, CIE1931_Y, CIE1931_Z, Palette::Black, Palette::Black);

		// MultiLobe
		DrawValues(CalcWavelengthes, CIEMultiLobe_X, CIEMultiLobe_Y, CIEMultiLobe_Z, Palette::Red, Palette::Green);
	}
}
