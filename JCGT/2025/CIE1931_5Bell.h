#pragma once
#include <Siv3D.hpp>

void CIE1931_5Bell()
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

	auto CalculateCIE1931_4Bell = [](Array<double>& waves, Array<double>& X, Array<double>& Y, Array<double>& Z)
		{
			for (double wave = 300.0; wave <= 750.0; wave += 5.0)
			{
				waves.push_back(wave);
			}

			auto GaussDistLog = [](double wave, double alpha, double mu, double sigma)
				{
					double xi = (wave - mu) / sigma;
					xi = alpha - 0.5 * xi * xi;
					return xi;
				};

			auto GTanh = [](double wave, double b, double alpha, double beta)
				{
					return b / (1 + Exp(beta * (alpha - wave)));
				};

			Array<std::tuple<double, double, double>> sumCoefficient = {
				{ 0.7304976207349860, 452.5297336228391, 20.60153269361097},
				{-0.5683823857126062, 432.2632626350546,  8.05387040216984},
				{ 0.4168268527612592, 567.4439468184589, 43.46416268038656},
				{-0.5633768244200599, 606.9185881476856, 25.61388706857940}
			};

			Array<std::tuple<double, double, double>> yCoefficient = {
				{ 1.600404860912704, 501.9860431847335, 0.0967263685684289},
				{-0.795021502864029, 513.9299605406615, 0.0880945246659205},
				{-0.550158219285666, 572.0872705578895, 0.0499776298150452}
			};

			Array<std::tuple<double, double, double>> zCoefficient = {
				{ 0.874133029446886, 500.8983014874504, -0.1077722698177666},
				{-0.052270453941553, 468.5450251804331, -0.0793078501523803}
			};

			for (const double& waveLength : waves)
			{
				Array<double> xk;
				for (const auto& p : sumCoefficient)
				{
					auto [alpha, mu, sigma] = p;
					double x = GaussDistLog(waveLength, alpha, mu, sigma);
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
					}) + 0.007924552985637224;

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

	auto CalculateCIE1931_5Bell = [](Array<double>& waves, Array<double>& X, Array<double>& Y, Array<double>& Z)
		{
			auto GaussDistLog = [](double wave, double alpha, double mu, double sigma)
				{
					double xi = (wave - mu) / sigma;
					xi = alpha - 0.5 * xi * xi;
					return xi;
				};

			auto GTanh = [](double wave, double b, double alpha, double beta)
				{
					return b / (1 + Exp(beta * (alpha - wave)));
				};

			Array<std::tuple<double, double, double>> sumCoefficient = {
				{ 0.728039840518760, 452.5373300487677, 20.63998741455027},
				{-0.903768754848100, 436.5072798146079,  6.80213865708983},
				{-1.142203568915948, 426.6964514807404,  5.82897816302603},
				{ 0.418410092402545, 567.5101202778363, 43.44030592589013},
				{-0.567908922578286, 606.9866079746189, 25.57205199243601}

			};

			Array<std::tuple<double, double, double>> yCoefficient = {
				{ 1.606156428203371, 502.0075537941163, 0.0967029313067696},
				{-0.800580541463583, 513.8824977974497, 0.0881332765655076},
				{-0.550389264835406, 572.0735758547771, 0.0499662323614685}
			};

			Array<std::tuple<double, double, double>> zCoefficient = {
				{0.878531722389920, 500.8587238060737, -0.1076130311623401},
				{-0.056933268287903, 470.2562688668381, -0.0756868208907367}
			};

			for (const double& waveLength : waves)
			{
				Array<double> xk;
				for (const auto& p : sumCoefficient)
				{
					auto [alpha, mu, sigma] = p;
					double x = GaussDistLog(waveLength, alpha, mu, sigma);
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
					}) + 0.007958436344230262;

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

	// CIE1931
	Array<double> CIE1931_X;
	Array<double> CIE1931_Y;
	Array<double> CIE1931_Z;
	LoadCIEData(U"example/csv/ciexyz31.csv", 2, &wavelengthes, CIE1931_X, CIE1931_Y, CIE1931_Z);


	// CIE1931 4-Bell
	Array<double> CIE4Bell_X;
	Array<double> CIE4Bell_Y;
	Array<double> CIE4Bell_Z;
	CalculateCIE1931_4Bell(CalcWavelengthes, CIE4Bell_X, CIE4Bell_Y, CIE4Bell_Z);

	// CIE1931 5-Bell
	Array<double> CIE5Bell_X;
	Array<double> CIE5Bell_Y;
	Array<double> CIE5Bell_Z;
	CalculateCIE1931_5Bell(CalcWavelengthes, CIE5Bell_X, CIE5Bell_Y, CIE5Bell_Z);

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
		// CIE1931
		DrawValues(wavelengthes, CIE1931_X, CIE1931_Y, CIE1931_Z, Palette::Black, Palette::Black);

		// 4-bell
		DrawValues(CalcWavelengthes, CIE4Bell_X, CIE4Bell_Y, CIE4Bell_Z, Palette::Red, Palette::Green, true, false);

		// 5-bell
		DrawValues(CalcWavelengthes, CIE5Bell_X, CIE5Bell_Y, CIE5Bell_Z, Palette::Red, Palette::Green, true, true);
	}
}
