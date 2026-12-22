#pragma once
#include <Siv3D.hpp>

void CIE2006_Bell()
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

	auto CalculateCIE2006_4Bell = [](Array<double>& waves, Array<double>& X, Array<double>& Y, Array<double>& Z)
		{
			for (double wave = 300.0; wave <= 750.0; wave += 5.0)
			{
				waves.push_back(wave);
			}

			auto GaussDist = [](double wave, double alpha, double mu, double sigma)
				{
					double xi = (wave - mu) / sigma;
					xi *= - 0.5 * xi;
					return alpha * Exp(xi);
				};

			auto GTanh = [](double wave, double b, double alpha, double beta)
				{
					return b / (1 + Exp(beta * (alpha - wave)));
				};

			Array<std::tuple<double, double, double>> sumCoefficient = {
				{ 2.605012055283252, 445.7668485640095, 23.14309879841652},
				{-0.314307881078188, 408.0264343904196, 13.30605377976121},
				{ 1.511653540115590, 564.3273508147732, 43.86406048075107},
				{ 0.724319840671647, 602.4050134186697, 26.95852200057060}

			};

			Array<std::tuple<double, double, double>> yCoefficient = {
				{ 1.655232532676624, 496.0225842260226, 0.0940040560979135},
				{-0.882412295132495, 508.6195175531420, 0.0854002697866431},
				{-0.522401459522991, 566.6539314590724, 0.0469713798572837}
			};

			Array<std::tuple<double, double, double>> zCoefficient = {
				{ 0.814400217503125, 494.8830740979026, -0.1141010679452479},
				{-0.017307280754015, 417.3157658040260, -0.1249653418510202}
			};

			for (const double& waveLength : waves)
			{
				Array<double> xk;
				for (const auto& p : sumCoefficient)
				{
					auto [alpha, mu, sigma] = p;
					double x = GaussDist(waveLength, alpha, mu, sigma);
					xk.push_back(x);
				}

				// 最小のxiを取り出して、足し合わせる
				double xi_min = *std::max_element(xk.begin(), xk.end()) - 36.737;
				double sum = std::accumulate(xk.begin(), xk.end(), 0.0,
					[xi_min](double sum, double v)
					{
						return sum + v;
					});

				double y = std::accumulate(yCoefficient.begin(), yCoefficient.end(), 0.0,
					[waveLength, GTanh](double sum, const std::tuple<double, double, double>& p)
					{
						auto [b, alpha, beta] = p;
						return sum + GTanh(waveLength, b, alpha, beta);
					}) + 0.02471842878864087;

				double z = std::accumulate(zCoefficient.begin(), zCoefficient.end(), 0.0,
					[waveLength, GTanh](double sum, const std::tuple<double, double, double>& p)
					{
						auto [b, alpha, beta] = p;
						return sum + GTanh(waveLength, b, alpha, beta);
					});

				double x = 1.0 - (y + z);
				X.push_back(x * sum); Y.push_back(y * sum); Z.push_back(z * sum);
			}
		};

	auto CalculateCIE2006_5Bell = [](Array<double>& waves, Array<double>& X, Array<double>& Y, Array<double>& Z)
		{
			auto GaussDist = [](double wave, double alpha, double mu, double sigma)
				{
					double xi = (wave - mu) / sigma;
					xi *= -0.5 * xi;
					return alpha * Exp(xi);
				};

			auto GTanh = [](double wave, double b, double alpha, double beta)
				{
					return b / (1 + Exp(beta * (alpha - wave)));
				};

			Array<std::tuple<double, double, double>> sumCoefficient = {
				{ 2.601465237763652, 444.9690175880559, 23.41208275758069},
				{-0.377356553807169, 409.2029323059931, 14.04237621680723},
				{ 1.496377038878046, 563.9614551645627, 43.98713600952570},
				{ 0.740279064409108, 602.0790133229502, 27.16176930506538},
				{ 0.094641563252606, 468.2469910168474,  4.40855081217348}
			};

			Array<std::tuple<double, double, double>> yCoefficient = {
				{ 1.655201623878058, 496.0228056986923, 0.0940112871249935},
				{-0.882411544488147, 508.6201610702398, 0.0854085364767980},
				{-0.522418843966930, 566.6530193461788, 0.0469709852198267}
			};

			Array<std::tuple<double, double, double>> zCoefficient = {
				{ 0.814268466724627, 494.8817931234905, -0.1141463923281692},
				{-0.017194984649113, 417.3435968188842, -0.1255487308359413}
			};

			for (const double& waveLength : waves)
			{
				Array<double> xk;
				for (const auto& p : sumCoefficient)
				{
					auto [alpha, mu, sigma] = p;
					double x = GaussDist(waveLength, alpha, mu, sigma);
					xk.push_back(x);
				}

				// 最小のxiを取り出して、足し合わせる
				double xi_min = *std::max_element(xk.begin(), xk.end()) - 36.737;
				double sum = std::accumulate(xk.begin(), xk.end(), 0.0,
					[xi_min](double sum, double v)
					{
						return sum + (v > xi_min ? Exp(v) : 0.0);
					});

				double y = std::accumulate(yCoefficient.begin(), yCoefficient.end(), 0.0,
					[waveLength, GTanh](double sum, const std::tuple<double, double, double>& p)
					{
						auto [b, alpha, beta] = p;
						return sum + GTanh(waveLength, b, alpha, beta);
					}) + 0.02476692835873409;

				double z = std::accumulate(zCoefficient.begin(), zCoefficient.end(), 0.0,
					[waveLength, GTanh](double sum, const std::tuple<double, double, double>& p)
					{
						auto [b, alpha, beta] = p;
						return sum + GTanh(waveLength, b, alpha, beta);
					});

				double x = 1.0 - (y + z);
				X.push_back(x * sum); Y.push_back(y * sum); Z.push_back(z * sum);
			}
		};

	// 波長
	Array<double> wavelengthes;
	Array<double> CalcWavelengthes;

	// CIE2006
	Array<double> CIE2006_X;
	Array<double> CIE2006_Y;
	Array<double> CIE2006_Z;
	LoadCIEData(U"example/csv/CIE_cfb_stv_10deg.csv", 2, &wavelengthes, CIE2006_X, CIE2006_Y, CIE2006_Z);


	// CIE2006 4-Bell
	Array<double> CIE4Bell_X;
	Array<double> CIE4Bell_Y;
	Array<double> CIE4Bell_Z;
	CalculateCIE2006_4Bell(CalcWavelengthes, CIE4Bell_X, CIE4Bell_Y, CIE4Bell_Z);

	// CIE2006 5-Bell
	Array<double> CIE5Bell_X;
	Array<double> CIE5Bell_Y;
	Array<double> CIE5Bell_Z;
	CalculateCIE2006_5Bell(CalcWavelengthes, CIE5Bell_X, CIE5Bell_Y, CIE5Bell_Z);

	auto minWave = Min(CalcWavelengthes.front(), wavelengthes.front());
	auto maxWave = Max(CalcWavelengthes.back(), wavelengthes.back());

	constexpr int offset = 15;

	auto sceneSize = Scene::Size();
	Vec2 sceneMin = Vec2{ offset,offset };
	Vec2 sceneMax = sceneSize - Vec2{ offset,offset };

	auto DrawValues = [&](const Array<double>& waves, const Array<double>& color_X, const Array<double>& color_Y, const Array<double>& color_Z, const ColorF& XColor, const ColorF& YColor, bool isDot = false, bool isOther = false)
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

				if (!isDot)
				{
					Line{ start, end }.draw(XColor);
				}
				else
				{
					if (isOther)
					{
						Shape2D::Rhombus(5.0, 5.0, start).draw(XColor);
					}
					else
					{
						Circle{ start, 2.0 }.draw(XColor);
					}
				}

				// Y描画
				start = { (waves[i] - minWave) / (maxWave - minWave), 1.0 - (current_G - minValue) / (maxValue - minValue) };
				start.x = Math::Lerp(sceneMin.x, sceneMax.x, start.x);
				start.y = Math::Lerp(sceneMin.y, sceneMax.y, start.y);
				end = { (waves[i + 1] - minWave) / (maxWave - minWave), 1.0 - (next_G - minValue) / (maxValue - minValue) };
				end.x = Math::Lerp(sceneMin.x, sceneMax.x, end.x);
				end.y = Math::Lerp(sceneMin.y, sceneMax.y, end.y);

				if (!isDot)
				{
					Line{ start, end }.draw(YColor);
				}
				else
				{
					if (isOther)
					{
						Shape2D::Rhombus(5.0, 5.0, start).draw(YColor);
					}
					else
					{
						Circle{ start, 2.0 }.draw(YColor);
					}
				}
			}
		};

	while (System::Update())
	{
		// CIE2006
		DrawValues(wavelengthes, CIE2006_X, CIE2006_Y, CIE2006_Z, Palette::Black, Palette::Black);

		// 4-bell
		DrawValues(CalcWavelengthes, CIE4Bell_X, CIE4Bell_Y, CIE4Bell_Z, Palette::Red, Palette::Green, true, false);

		// 5-bell
		DrawValues(CalcWavelengthes, CIE5Bell_X, CIE5Bell_Y, CIE5Bell_Z, Palette::Red, Palette::Green, true, true);
	}
}
