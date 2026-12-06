#pragma once
#include <Siv3D.hpp>

void CIE1931MultiLobe()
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

	auto CalculateSingleLobe = [](const Array<double>& wave, Array<double>& X, Array<double>& Y, Array<double>& Z)
		{
			auto CalcX = [](double wave)
				{
					double TermA = 1.065 * Exp(-0.5 * Pow((wave - 595.8) / 33.33, 2.0));
					double TermB = 0.366 * Exp(-0.5 * Pow((wave - 446.8) / 19.44, 2.0));
					return TermA + TermB;
				};

			auto CalcY = [](double wave)
				{
					return 1.014 * Exp(-0.5 * Pow((Log(wave) - Log(556.3)) / 0.075, 2.0));
				};

			auto CalcZ = [](double wave)
				{
					return 1.839 * Exp(-0.5 * Pow((Log(wave) - Log(449.8)) / 0.051, 2.0));
				};

			for (const auto& v : wave)
			{
				X.push_back(CalcX(v));
				Y.push_back(CalcY(v));
				Z.push_back(CalcZ(v));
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

	// CIE1931 SingleLobe
	Array<double> CIESingleLobe_X;
	Array<double> CIESingleLobe_Y;
	Array<double> CIESingleLobe_Z;
	CalculateSingleLobe(wavelengthes, CIESingleLobe_X, CIESingleLobe_Y, CIESingleLobe_Z);

	// CIE1931 MultiLobe
	Array<double> CIEMultiLobe_X;
	Array<double> CIEMultiLobe_Y;
	Array<double> CIEMultiLobe_Z;
	CalculateMultiLobe(wavelengthes, CIEMultiLobe_X, CIEMultiLobe_Y, CIEMultiLobe_Z);

	constexpr int offset = 15;

	auto sceneSize = Scene::Size();
	Vec2 sceneMin = Vec2{ offset,offset };
	Vec2 sceneMax = sceneSize - Vec2{ offset,offset };

	auto DrawValues = [&](const Array<double>& waves, const Array<double>& values, const ColorF color, bool isDot)
		{
			auto minWave = 350.0;
			auto maxWave = 850.0;

			auto minValue = 0.0;
			auto maxValue = 2.0;

			for (int i = 0; i < waves.size() - 1; i++)
			{
				Vec2 start{ (waves[i] - minWave) / (maxWave - minWave), 1.0 - (values[i] - minValue) / (maxValue - minValue) };
				start.x = Math::Lerp(sceneMin.x, sceneMax.x, start.x);
				start.y = Math::Lerp(sceneMin.y, sceneMax.y, start.y);
				Vec2 end{ (waves[i + 1] - minWave) / (maxWave - minWave), 1.0 - (values[i + 1] - minValue) / (maxValue - minValue) };
				end.x = Math::Lerp(sceneMin.x, sceneMax.x, end.x);
				end.y = Math::Lerp(sceneMin.y, sceneMax.y, end.y);

				if (isDot)
				{
					Line{ start, end }.draw(LineStyle::RoundDot, 5, color);
				}
				else
				{
					Line{ start, end }.draw(color);
				}
			}
		};

	auto DrawColorBar = [&]()
		{
			auto minWave = 350.0;
			auto maxWave = 850.0;

			auto GetThreshold = [&](int index, double current)
				{
					double minValue = wavelengthes[index - 1];
					double maxValue = wavelengthes[index];
					return Math::Saturate((current - minValue) / (maxValue - minValue));
				};

			auto GetColor = [](const Array<double>& values, int index, double threshold)
				{
					double minValue = values[index - 1];
					double maxValue = values[index];
					return 1.0 - Math::Lerp(minValue, maxValue, threshold);
				};

			auto BrutonWaveLengthColor = [](const double waveLength)
				{
					ColorF color = Palette::Black;

					if (380.0 <= waveLength && waveLength < 440.0)
					{
						color.r = -(waveLength - 440.0) / (440.0 - 380.0);
						color.b = 1.0;
					}
					else if (440.0 <= waveLength && waveLength < 490.0)
					{
						color.g = (waveLength - 440.0) / (490.0 - 440.0);
						color.b = 1.0;
					}
					else if (490.0 <= waveLength && waveLength < 510.0)
					{
						color.g = 1.0;
						color.b = -(waveLength - 510.0) / (510.0 - 490.0);
					}
					else if (510.0 <= waveLength && waveLength < 580)
					{
						color.r = (waveLength - 510.0) / (580.0 - 510.0);
						color.g = 1.0;
					}
					else if (580.0 <= waveLength && waveLength < 645.0)
					{
						color.r = 1.0;
						color.g = -(waveLength - 645.0) / (645.0 - 580.0);
					}
					else if (645.0 <= waveLength && waveLength <= 780.0)
					{
						color.r = 1.0;
					}

					// スペクトルの端ではフェードするように
					double factor = 0.0;
					if (380.0 <= waveLength && waveLength < 420.0)
					{
						// 左端
						factor = 0.3 + 0.7 * (waveLength - 380.0) / (420.0 - 380.0);
					}
					else if (420.0 <= waveLength && waveLength < 701)
					{
						// 中間
						factor = 1.0;
					}
					else if (701.0 <= waveLength && waveLength <= 780.0)
					{
						factor = 0.3 + 0.7 * (780.0 - waveLength) / (780.0 - 701.0);
					}

					return color * factor;
				};

			for (double i = minWave; i < maxWave; i += 1.0)
			{
				Vec2 start{ (i - minWave) / (maxWave - minWave), sceneMax.y };
				start.x = Math::Lerp(sceneMin.x, sceneMax.x, start.x);

				double next = (i + 10.0 - minWave) / (maxWave - minWave);
				next = Math::Lerp(sceneMin.x, sceneMax.x, next);

				RectF{ start.x, start.y, next - start.x, offset }.draw(BrutonWaveLengthColor(i));
			}
		};

	auto DrawAxis = [&]()
		{
			auto minWave = 350.0;
			auto maxWave = 850.0;

			auto minValue = 0.0;
			auto maxValue = 2.0;

			double threshold = 1.0 - (0.0 - minValue) / (maxValue - minValue);

			double lineStandard = 0.01;

			for (int i = minWave; i <= maxWave; i += 1)
			{
				Vec2 start{ (i - minWave) / (maxWave - minWave), threshold };
				start.x = Math::Lerp(sceneMin.x, sceneMax.x, start.x);
				start.y = Math::Lerp(sceneMin.y, sceneMax.y, start.y);
				Vec2 end{ (i - minWave) / (maxWave - minWave), (i - 50) % 100 == 0 ? threshold - lineStandard * 5 : threshold - lineStandard };
				end.x = Math::Lerp(sceneMin.x, sceneMax.x, end.x);
				end.y = Math::Lerp(sceneMin.y, sceneMax.y, end.y);

				Line{ start, end }.draw(Palette::Black);
			}
		};

	while (System::Update())
	{
		DrawColorBar();
		DrawAxis();

		// CIE1931
		DrawValues(wavelengthes, CIE1931_X, Palette::Red, false);
		DrawValues(wavelengthes, CIE1931_Y, Palette::Green, false);
		DrawValues(wavelengthes, CIE1931_Z, Palette::Blue, false);

		// SingleLobe
		DrawValues(wavelengthes, CIESingleLobe_X, Palette::Blue, true);
		DrawValues(wavelengthes, CIESingleLobe_Y, Palette::Blue, true);
		DrawValues(wavelengthes, CIESingleLobe_Z, Palette::Blue, true);

		// MultiLobe
		DrawValues(wavelengthes, CIEMultiLobe_X, Palette::Red, true);
		DrawValues(wavelengthes, CIEMultiLobe_Y, Palette::Red, true);
		DrawValues(wavelengthes, CIEMultiLobe_Z, Palette::Red, true);
	}
}
