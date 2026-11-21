#pragma once
#include <Siv3D.hpp>

void MacAdamPlot()
{
	Scene::SetBackground(Palette::White);
	Window::Resize({ 850,950 });

	constexpr int sceneOffset = 15;
	auto sceneSize = Scene::Size();
	Vec2 sceneMin = Vec2::One() * sceneOffset;
	Vec2 sceneMax = sceneSize - sceneMin;

	Vec2 X_BOUND = Vec2{ -0.05, 0.8 };
	Vec2 Y_BOUND = Vec2{ -0.05, 0.9 };

	struct MacAdamEllipses
	{
		MacAdamEllipses()
		{
			// Observe側を代入
			m_observe =
			{
				// 25データ
				std::make_tuple(62.5,  Ellipse{0.160, 0.057, 0.85, 0.35}),
				std::make_tuple(77.0,  Ellipse{0.187, 0.118, 2.20, 0.55}),
				std::make_tuple(55.5,  Ellipse{0.253, 0.125, 2.50, 0.50}),
				std::make_tuple(105.0, Ellipse{0.150, 0.680, 9.60, 2.30}),
				std::make_tuple(112.5, Ellipse{0.131, 0.521, 4.70, 2.00}),
				std::make_tuple(100.0, Ellipse{0.212, 0.550, 5.80, 2.30}),
				std::make_tuple(92.0,  Ellipse{0.258, 0.450, 5.00, 2.00}),
				std::make_tuple(110.0, Ellipse{0.152, 0.365, 3.80, 1.90}),
				std::make_tuple(75.5,  Ellipse{0.280, 0.385, 4.00, 1.50}),
				std::make_tuple(70.0,  Ellipse{0.380, 0.498, 4.40, 1.20}),
				std::make_tuple(104.0, Ellipse{0.160, 0.200, 2.10, 0.95}),
				std::make_tuple(72.0,  Ellipse{0.228, 0.250, 3.10, 0.90}),
				std::make_tuple(58.0,  Ellipse{0.305, 0.323, 2.30, 0.90}),
				std::make_tuple(65.5,  Ellipse{0.385, 0.393, 3.80, 1.60}),
				std::make_tuple(51.0,  Ellipse{0.472, 0.399, 3.20, 1.40}),
				std::make_tuple(20.0,  Ellipse{0.527, 0.350, 2.60, 1.30}),
				std::make_tuple(28.5,  Ellipse{0.475, 0.300, 2.90, 1.10}),
				std::make_tuple(29.5,  Ellipse{0.510, 0.236, 2.40, 1.20}),
				std::make_tuple(13.0,  Ellipse{0.596, 0.283, 2.60, 1.30}),
				std::make_tuple(60.0,  Ellipse{0.344, 0.284, 2.30, 0.90}),
				std::make_tuple(47.0,  Ellipse{0.390, 0.237, 2.50, 1.00}),
				std::make_tuple(34.5,  Ellipse{0.441, 0.198, 2.80, 0.95}),
				std::make_tuple(57.5,  Ellipse{0.278, 0.223, 2.40, 0.55}),
				std::make_tuple(54.0,  Ellipse{0.300, 0.163, 2.90, 0.60}),
				std::make_tuple(40.0,  Ellipse{0.365, 0.153, 3.60, 0.95}),
			};

			m_calculate =
			{
				// 25データ

				std::make_tuple(62.3,  Ellipse{0.160, 0.057, 0.94, 0.30}),
				std::make_tuple(74.8,  Ellipse{0.187, 0.118, 2.31, 0.44}),
				std::make_tuple(54.8,  Ellipse{0.253, 0.125, 2.49, 0.49}),
				std::make_tuple(102.9, Ellipse{0.150, 0.680, 9.09, 2.21}),
				std::make_tuple(110.5, Ellipse{0.131, 0.521, 4.67, 2.10}),
				std::make_tuple(100.0, Ellipse{0.212, 0.550, 5.63, 2.30}),
				std::make_tuple(88.5,  Ellipse{0.258, 0.450, 4.54, 2.08}),
				std::make_tuple(111.0, Ellipse{0.152, 0.365, 3.81, 1.86}),
				std::make_tuple(74.6,  Ellipse{0.280, 0.385, 4.26, 1.46}),
				std::make_tuple(69.4,  Ellipse{0.380, 0.498, 4.23, 1.32}),
				std::make_tuple(95.4,  Ellipse{0.160, 0.200, 2.08, 0.94}),
				std::make_tuple(70.9,  Ellipse{0.228, 0.250, 3.09, 0.82}),
				std::make_tuple(57.2,  Ellipse{0.305, 0.323, 2.55, 0.68}),
				std::make_tuple(65.5,  Ellipse{0.385, 0.393, 3.70, 1.48}),
				std::make_tuple(54.0,  Ellipse{0.472, 0.399, 3.21, 1.30}),
				std::make_tuple(22.8,  Ellipse{0.527, 0.350, 2.56, 1.27}),
				std::make_tuple(29.1,  Ellipse{0.475, 0.300, 2.89, 0.99}),
				std::make_tuple(30.7,  Ellipse{0.510, 0.236, 2.40, 1.15}),
				std::make_tuple(11.1,  Ellipse{0.596, 0.283, 2.49, 1.15}),
				std::make_tuple(65.7,  Ellipse{0.344, 0.284, 2.24, 0.97}),
				std::make_tuple(44.2,  Ellipse{0.390, 0.237, 2.43, 0.98}),
				std::make_tuple(33.7,  Ellipse{0.441, 0.198, 2.73, 0.90}),
				std::make_tuple(60.3,  Ellipse{0.278, 0.223, 2.34, 0.61}),
				std::make_tuple(53.4,  Ellipse{0.300, 0.163, 3.01, 0.60}),
				std::make_tuple(38.6,  Ellipse{0.365, 0.153, 4.12, 0.90}),
			};

		}

		Array<std::pair<double, Ellipse>> m_calculate;
		Array<std::pair<double, Ellipse>> m_observe;
	};

	MacAdamEllipses macAdam;
	for (auto& v : macAdam.m_calculate)
	{
		// CenterをScene座標にしておく
		Vec2 center = v.second.center;
		center.x = (center.x - X_BOUND.x) / (X_BOUND.y - X_BOUND.x);
		center.y = 1.0 - (center.y - Y_BOUND.x) / (Y_BOUND.y - Y_BOUND.x);
		center.x = Math::Lerp(sceneMin.x, sceneMax.x, center.x);
		center.y = Math::Lerp(sceneMin.y, sceneMax.y, center.y);

		v.second.setCenter(center);
	}

	for (auto& v : macAdam.m_observe)
	{
		// CenterをScene座標にしておく
		Vec2 center = v.second.center;
		center.x = (center.x - X_BOUND.x) / (X_BOUND.y - X_BOUND.x);
		center.y = 1.0 - (center.y - Y_BOUND.x) / (Y_BOUND.y - Y_BOUND.x);
		center.x = Math::Lerp(sceneMin.x, sceneMax.x, center.x);
		center.y = Math::Lerp(sceneMin.y, sceneMax.y, center.y);

		v.second.setCenter(center);
	}

	Image image(Scene::Size(), Palette::White);
	DynamicTexture texture(image);

	CSV csvData{ U"example/csv/ciexyz31.csv" };
	if (!csvData) { throw Error(U"Failed to load csv."); }

	Array<double> wavelengthes;
	Array<double> color_X;
	Array<double> color_Y;
	Array<double> color_Z;

	int rows = 2; // コメント二行を飛ばした位置から開始

	while (true)
	{
		const double waveLength = Parse<double>(csvData[rows][0]);
		if (800 < waveLength) { break; }

		// データの抽出
		wavelengthes.push_back(waveLength);
		Float3 entry{ Parse<double>(csvData[rows][1]),Parse<double>(csvData[rows][2]), Parse<double>(csvData[rows][3]) };

		// XYZなので、そのまま突っ込む
		color_X.push_back(entry.x);
		color_Y.push_back(entry.y);
		color_Z.push_back(entry.z);

		rows++;
	}

	const Font font{ FontMethod::SDF, 10 };

	auto DrawLines = [&]()
		{
			for (int i = 0; i < wavelengthes.size(); i++)
			{
				int index = i + 1 < wavelengthes.size() ? i + 1 : 0;
				const Vec3 valueCurrent{ color_X[i], color_Y[i], color_Z[i] };
				const Vec3 valueNext{ color_X[index], color_Y[index], color_Z[index] };

				const double currentSum = valueCurrent.dot(Vec3::One());
				const double nextSum = valueNext.dot(Vec3::One());

				const double current_R = color_X[i] / currentSum, current_G = color_Y[i] / currentSum;
				const double next_R = color_X[index] / nextSum, next_G = color_Y[index] / nextSum;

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

				Line{ start, end }.overwrite(image, Palette::Red);
				Circle{ start, 2 }.overwrite(image, Palette::Blue);
				font(Format(wavelengthes[i])).paintAt
				(image, start + Line{ start, end }.normal() * offset, Palette::Black);
			}
		};

	auto DrawInsides = [&]()
		{
			struct Edge
			{
				Vec2 m_origin;
				Vec2 m_length;
			};

			Array<Edge> edges;

			for (int i = 0; i < wavelengthes.size() - 1; i++)
			{
				bool isVisible = wavelengthes[i + 1] <= 700;

				const Vec3 valueCurrent{ color_X[i], color_Y[i], color_Z[i] };
				int index = isVisible ? i + 1 : 0;
				const Vec3 valueNext{ color_X[index], color_Y[index], color_Z[index] };

				const double currentSum = valueCurrent.dot(Vec3::One());
				const double nextSum = valueNext.dot(Vec3::One());

				const double current_X = color_X[i] / currentSum, current_Y = color_Y[i] / currentSum;
				const double next_X = color_X[index] / nextSum, next_Y = color_Y[index] / nextSum;

				// 線をつくる
				Vec2 start;
				start.x = (current_X - X_BOUND.x) / (X_BOUND.y - X_BOUND.x);
				start.y = 1.0 - (current_Y - Y_BOUND.x) / (Y_BOUND.y - Y_BOUND.x);
				start.x = Math::Lerp(sceneMin.x, sceneMax.x, start.x);
				start.y = Math::Lerp(sceneMin.y, sceneMax.y, start.y);

				Vec2 end;
				end.x = (next_X - X_BOUND.x) / (X_BOUND.y - X_BOUND.x);
				end.y = 1.0 - (next_Y - Y_BOUND.x) / (Y_BOUND.y - Y_BOUND.x);
				end.x = Math::Lerp(sceneMin.x, sceneMax.x, end.x);
				end.y = Math::Lerp(sceneMin.y, sceneMax.y, end.y);

				// edgeを作成
				Edge e;
				e.m_origin = start;
				e.m_length = start.xy() - end.xy();
				edges.push_back(e);

				if (!isVisible)
				{
					break;
				}
			}

			for (int x = sceneMin.x; x <= sceneMax.x; x++)
			{
				for (int y = sceneMin.x; y < sceneMax.y; y++)
				{
					bool isInside = true;
					for (const auto& edge : edges)
					{
						double compare =
							(static_cast<double>(x) - edge.m_origin.x) * edge.m_length.y
							- (static_cast<double>(y) - edge.m_origin.y) * edge.m_length.x;

						if (Abs(edge.m_length.x) <= 1 || Abs(edge.m_length.y) <= 1)
						{
							continue;
						}

						if (compare < 0.0) {
							isInside = false; break;
						}
					}

					if (isInside)
					{
						// RGをカラーに
						double X = (x - sceneMin.x) / (sceneMax.x - sceneMin.x);
						double Y = 1.0 - (y - sceneMin.y) / (sceneMax.y - sceneMin.y);
						X = Math::Lerp(X_BOUND.x, X_BOUND.y, X);
						Y = Math::Lerp(Y_BOUND.x, Y_BOUND.y, Y);

						// Bを求める
						double Z = 1.0 - X - Y;

						// XYZからRGBに戻して色にする
						Vec3 entry = Vec3{ X,Y,Z };
						Vec3 color;
						color.x = entry.dot({ 0.418466, -0.158661, -0.082835 });
						color.y = entry.dot({ -0.091169, 0.252431, 0.015707 });
						color.z = entry.dot({ 0.000921, -0.002550, 0.178599 });
						color /= color.maxComponent();

						image[y][x] = ColorF{ color,1.0 }.applySRGBCurve();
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

	auto DrawMacAdam = [&]()
		{
			for (const auto& v : macAdam.m_calculate)
			{
				double angle = v.first;
				auto ellipse = v.second;
				const Transformer2D transformer{ Mat3x2::Rotate(ToRadians(-angle), ellipse.center) };
				ellipse.scaled(10.0).drawFrame(1.0, Palette::Black);
			}
		};

	Array<Triangle> triangles;
	double targetAngle;
	Ellipse targetEllipse;
	auto ConstructMacAdamTriangle = [&]()
		{
			Subdivision2D div{ Scene::Rect()};

			// 楕円の全頂点を突っ込む
			for (const auto& v : macAdam.m_calculate)
			{
				auto ellipse = v.second;
				div.addPoint(ellipse.center);
			}

			// ドロネー三角形分割
			div.calculateTriangles(triangles);
		};

	auto DrawMacAdamTriangle = [&]()
		{
			for (const auto& t : triangles)
			{
				t.drawFrame(1.0, Palette::Black);
			}
		};

	auto DrawMacAdamInterPolate = [&]()
		{
			auto ellipse = targetEllipse;
			const Transformer2D transformer{ Mat3x2::Rotate(ToRadians(-targetAngle), targetEllipse.center) };
			targetEllipse.scaled(10.0).drawFrame(3.0, Palette::White);
		};

	Vec2 targetPos;
	bool isDrawTarget = false;

	auto InterpolateMacAdam = [&]()
		{
			// 三角形の内側にあるものを探す
			bool isInside = false;
			Triangle* target = nullptr;
			for (auto& t : triangles)
			{
				if (t.contains(targetPos))
				{
					isInside = true;
					target = &t;
				}
			}
			isDrawTarget = isInside;
			if (!isInside) { return; }

			// 重心座標系uvwを計算
			auto p0 = target->p0, p1 = target->p1, p2 = target->p2;
			double polyArea = Cross(p1 - p0, p2 - p0);
			const double u = Abs(Cross(p1 - p0, targetPos - p0) / polyArea);
			const double v = Abs(Cross(p2 - p0, targetPos - p0) / polyArea);
			const double w = Abs(Cross(p2 - p1, targetPos - p1) / polyArea);

			// 点を持つ楕円を探索
			auto FindPoints = [&](Vec2 p, Ellipse& e, double& a)
				{
					double distance = 1e+10;
					for (const auto& d : macAdam.m_calculate)
					{
						const auto& ellipse = d.second;
						const double length = (ellipse.center - p).length();
						if (length < distance)
						{
							distance = length;
							e = ellipse;
							a = d.first;
						}
					}
				};

			Ellipse e0, e1, e2; double a0, a1, a2;
			FindPoints(p0, e0, a0); FindPoints(p1, e1, a1); FindPoints(p2, e2, a2);

			// 補間
			auto center = e0.center * w + e1.center * v + e2.center * u;
			auto axes = e0.axes * w + e1.axes * v + e2.axes * u;
			targetAngle = a0 * w + a1 * v + a2 * u;
			targetEllipse.setCenter(center);
			targetEllipse.setAxes(axes);
		};

	// XYZ色度図
	DrawAxis();
	DrawLines();
	DrawInsides();
	ConstructMacAdamTriangle();

	texture.fill(image);

	while (System::Update())
	{
		texture.draw();

		// MacAdam
		DrawMacAdam();
		DrawMacAdamTriangle();

		if (isDrawTarget)
		{
			DrawMacAdamInterPolate();
		}

		if (MouseL.down())
		{
			targetPos = Cursor::PosF();
			InterpolateMacAdam();
		}
	}
}
