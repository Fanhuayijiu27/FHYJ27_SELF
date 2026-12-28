#include "SpyFunctions.h"
#include <NXOpen/TaggedObject.hxx>
#include <NXOpen/Edge.hxx>
#include <NXOpen/Face.hxx>
#include <vector>
#include <algorithm>
#include <NXOpen/NXObjectManager.hxx>


using namespace NXOpen;
//--------------------------20221220新增 凸台特征识别fxy--------------------------------------------------

void DistinguishBossOutOrIn(std::vector<NormalBoss*>&Feature_NormalBoss, std::vector<NoSideBoss*>&Feature_NoSideBoss, std::vector<DoubleLayerBoss*>&Feature_DoubleLayerBoss, double _Approach_Point[3])
{
	for (std::vector<NormalBoss*>::size_type i = 0; i != Feature_NormalBoss.size(); i++)
	{
		Face *EachFace;
		EachFace = Feature_NormalBoss[i]->TopFaceVector[0];

		int type = 0;       //判断面类型
		int norm_dir = 0;   //1=外R，-1=内R
		double point[3];  //轴中心 点
		double dir[3];    //轴方向
		double box[6];    //极点坐标
		double radius;    //半径 圆锥=最小半径 + 最大半径 /2
		double rad_data;
		UF_MODL_ask_face_data(EachFace->Tag(), &type, point, dir, box, &radius, &rad_data, &norm_dir);

		Vector3d EachFaceVector1;
		Vector3d PointToPointVector2;
		EachFaceVector1.X = dir[0]; EachFaceVector1.Y = dir[1]; EachFaceVector1.Z = dir[2];
		PointToPointVector2.X = point[0] - _Approach_Point[0]; PointToPointVector2.Y = point[1] - _Approach_Point[1]; PointToPointVector2.Z = point[2] - _Approach_Point[2];
		double Angle0 = get_Angle_Two_vector3d(EachFaceVector1, PointToPointVector2);

		if (Angle0<(PI / 2))
		{
			Feature_NormalBoss[i]->OutOrIn = 1;
		}
		else
		{
			Feature_NormalBoss[i]->OutOrIn = 0;
		}

	}

	for (std::vector<NoSideBoss*>::size_type i = 0; i != Feature_NoSideBoss.size(); i++)
	{
		Face *EachFace;
		EachFace = Feature_NoSideBoss[i]->TopFaceVector[0];

		int type = 0;       //判断面类型
		int norm_dir = 0;   //1=外R，-1=内R
		double point[3];  //轴中心 点
		double dir[3];    //轴方向
		double box[6];    //极点坐标
		double radius;    //半径 圆锥=最小半径 + 最大半径 /2
		double rad_data;
		UF_MODL_ask_face_data(EachFace->Tag(), &type, point, dir, box, &radius, &rad_data, &norm_dir);

		Vector3d EachFaceVector1;
		Vector3d PointToPointVector2;
		EachFaceVector1.X = dir[0]; EachFaceVector1.Y = dir[1]; EachFaceVector1.Z = dir[2];
		PointToPointVector2.X = point[0] - _Approach_Point[0]; PointToPointVector2.Y = point[1] - _Approach_Point[1]; PointToPointVector2.Z = point[2] - _Approach_Point[2];
		double Angle0 = get_Angle_Two_vector3d(EachFaceVector1, PointToPointVector2);

		if (Angle0<(PI / 2))
		{
			Feature_NoSideBoss[i]->OutOrIn = 1;
		}
		else
		{
			Feature_NoSideBoss[i]->OutOrIn = 0;
		}

	}

	for (std::vector<DoubleLayerBoss*>::size_type i = 0; i != Feature_DoubleLayerBoss.size(); i++)
	{
		Face *EachFace;
		EachFace = Feature_DoubleLayerBoss[i]->TopFaceVector[0];

		int type = 0;       //判断面类型
		int norm_dir = 0;   //1=外R，-1=内R
		double point[3];  //轴中心 点
		double dir[3];    //轴方向
		double box[6];    //极点坐标
		double radius;    //半径 圆锥=最小半径 + 最大半径 /2
		double rad_data;
		UF_MODL_ask_face_data(EachFace->Tag(), &type, point, dir, box, &radius, &rad_data, &norm_dir);

		Vector3d EachFaceVector1;
		Vector3d PointToPointVector2;
		EachFaceVector1.X = dir[0]; EachFaceVector1.Y = dir[1]; EachFaceVector1.Z = dir[2];
		PointToPointVector2.X = point[0] - _Approach_Point[0]; PointToPointVector2.Y = point[1] - _Approach_Point[1]; PointToPointVector2.Z = point[2] - _Approach_Point[2];
		double Angle0 = get_Angle_Two_vector3d(EachFaceVector1, PointToPointVector2);

		if (Angle0<(PI / 2))
		{
			Feature_DoubleLayerBoss[i]->OutOrIn = 1;
		}
		else
		{
			Feature_DoubleLayerBoss[i]->OutOrIn = 0;
		}
		
	}


}

void BossRecognitionAndCreate(std::vector<Face*>AllFaces, std::vector<Face*>SealFace_NormalBoss, std::vector<NormalBoss*>&Feature_NormalBoss,
	std::vector<Face*>SealFace_NoSideBoss, std::vector<NoSideBoss*>&Feature_NoSideBoss,
	std::vector<Face*>SealFace_DoubleLayerBoss, std::vector<DoubleLayerBoss*>&Feature_DoubleLayerBoss, NXOpen::Vector3d _Approach_Normal, NXOpen::Part* workPart)
{
	std::vector<Face*>PlanerFaces;
	/*std::vector<Face*>tibuFaces;*/
	/*tibuFaces.clear();*/

	for (std::vector<Face*>::size_type i = 0; i != AllFaces.size(); i++)//存入所有平面
	{
		Face *EachFace;
		EachFace = AllFaces[i];
		if (EachFace->SolidFaceType() == Face::FaceTypePlanar)
		{
			std::vector<Edge*>Edges;
			/*UF_UI_write_listing_window("测试0:\n");*/
			Edges.clear();
			Edges = EachFace->GetEdges();

			/*char message[13];
			UF_UI_open_listing_window();
			sprintf( message, "%d\n",Edges.size());
			UF_UI_write_listing_window("边界个数为:\n");
			UF_UI_write_listing_window(message);
			UF_UI_write_listing_window("测试1:\n");*/

			if (Edges.size()>50)
			{
				continue;
			}
			Vector3d PlanerVector;
			int Type;
			double Point[3];
			double Dir[3];
			double Box[6];
			double Radius[3];
			double RadData[3];
			int NormDir;
			UF_MODL_ask_face_data(EachFace->Tag(), &Type, Point, Dir, Box, Radius, RadData, &NormDir);//获取法向向量
			PlanerVector.X = Dir[0];
			PlanerVector.Y = Dir[1];
			PlanerVector.Z = Dir[2];
			double EachAngle;
			EachAngle = get_Angle_Two_vector3d(PlanerVector, _Approach_Normal);

			if (EachAngle<0.01 || EachAngle>3.13)
			{
				continue;
			}
			//------
			/*UF_OBJ_set_color(EachFace->Tag(),111);*/
			//------
			PlanerFaces.push_back(EachFace);
		}


	}//平面存储完毕
	

	/*Face* surfacemax = PlanerFaces[0];
	Face* surfacesecondmax = PlanerFaces[0];*/
	/*NXOpen::Part* workPart = NXOpen::Session::GetSession()->Parts()->Work();*/

	/*uc1601("这里没问题3", 1);*/

	/*for (std::vector<Face*>::size_type i = 0; i != PlanerFaces.size(); i++)
	{

	if (calcArea(workPart, PlanerFaces[i]) - calcArea(workPart, surfacemax) >= 0.01)
	{

	surfacesecondmax = surfacemax;
	surfacemax = PlanerFaces[i];
	}

	else if (calcArea(workPart, PlanerFaces[i]) - calcArea(workPart, surfacesecondmax) >= 0.01)
	{
	surfacesecondmax = PlanerFaces[i];
	}
	}
	uc1601("这里没问题3", 1);*/

	for (std::vector<Face*>::size_type i = 0; i != PlanerFaces.size(); i++)
	{
		Face *EachFace = PlanerFaces[i];
		std::vector<Face*>SideFaceVector;
		get_External_Adjacent_Faces(EachFace, SideFaceVector);




		bool RightFlag0 = false;
		int PlanerNum = 0;
		int BlendNum = 0;
		int CylinderNum = 0;
		int RevolutionNum = 0;
		int ConnectNum = 0;

		Face *ConnectFace;
		for (std::vector<Face*>::size_type j = 0; j != SideFaceVector.size(); j++)//顶面的邻面
		{
			
			Face *OtherFace = SideFaceVector[j];

			bool IsSmooth = IsTwoFaceSmooth(EachFace, OtherFace);
			//if (IsSmooth == true && (calcArea(workPart, surfacesecondmax) - calcArea(workPart, EachFace) >= 0.01))//有光滑的侧面就不行

			try
			{
				if (IsSmooth == true && abs(calcArea(workPart, EachFace) - 1644.37335) > 0.01)
				{

					/*tibuFaces.push_back(EachFace);*/
					RightFlag0 = 1;
					break;

				}
			}
			catch (exception& ex)
			{
				continue;
			}
			
			
			/*UF_OBJ_set_color(OtherFace->Tag(), 50);*/

			/*uc1601("这里没问题4", 1);*/
			if (OtherFace->SolidFaceType() == Face::FaceTypePlanar)//该邻面是平面（含侧面凸台）
			{
				PlanerNum++;

				/*UF_OBJ_set_color(OtherFace->Tag(), 99);*/

				std::vector<Face*>SideAdFaces;
				get_External_Adjacent_Faces(OtherFace, SideAdFaces);//邻面的邻面

				for (std::vector<Face*>::size_type t = 0; t != SideAdFaces.size(); t++)
				{

					if (SideAdFaces[t]->SolidFaceType() == Face::FaceTypeCylindrical)//二级邻面为柱面（顶角面）
					{
						int Begin_type = 0;       //判断面类型
						int Begin_norm_dir = 0;   //1=外R，-1=内R
						double Begin_point[3];  //轴中心 点
						double Begin_dir[3];    //轴方向
						double Begin_box[6];    //极点坐标
						double Begin_radius;    //半径 圆锥=最小半径 + 最大半径 /2
						double rad_data;
						UF_MODL_ask_face_data(SideAdFaces[t]->Tag(), &Begin_type, Begin_point, Begin_dir, Begin_box, &Begin_radius, &rad_data, &Begin_norm_dir);

						if (Begin_radius<1.5)
							//if(Begin_radius<2.5&&Is_Face_in_lpFace(SideAdFaces[t],SideFaceVector)==-1)
						{
							ConnectFace = SideAdFaces[t];
							ConnectNum++;
						}
					}
				}
			}
			else if (OtherFace->SolidFaceType() == Face::FaceTypeCylindrical)//该邻面是柱面
			{

				CylinderNum++;
			}
			else if (OtherFace->SolidFaceType() == Face::FaceTypeBlending)//该邻面是倒圆面
			{
				//------
				/*UF_OBJ_set_color(OtherFace->Tag(),79);*/
				//------
				BlendNum++;
			}
			else if (OtherFace->SolidFaceType() == Face::FaceTypeSurfaceOfRevolution)
			{
				//------
				/*UF_OBJ_set_color(OtherFace->Tag(),59);*/
				//------
				RevolutionNum++;
			}
			
		}



		if (RightFlag0)
		{

			continue;
		}


		/*uc1601("这里没问题5", 1);*/

		if (BlendNum == SideFaceVector.size())//第一次相邻面全部都是倒角面，无侧面凸台
		{
			
			NoSideBoss *Feature = new NoSideBoss;
			Feature->TopFaceVector.push_back(EachFace);
			PutFaceVectorIntoFaceVector(SideFaceVector, Feature->BottomCornerFaceVector);
			Feature_NoSideBoss.push_back(Feature);
			
		}

		else if (ConnectNum == 1)//多层凸台
		{

			
			DoubleLayerBoss *Feature = new DoubleLayerBoss;
			Feature->TopFaceVector.push_back(EachFace);
			Feature->ConnectFaceVector.push_back(ConnectFace);

			/*UF_OBJ_set_color(EachFace->Tag(), 79);*/

			bool DoubleRight = true;
			for (std::vector<Face*>::size_type j = 0; j != SideFaceVector.size(); j++)
			{
				Face *OtherFace = SideFaceVector[j];

				if (OtherFace->SolidFaceType() == Face::FaceTypeSurfaceOfRevolution)
				{
					DoubleRight = false;
					break;
				}
				else if (OtherFace->SolidFaceType() == Face::FaceTypeCylindrical || OtherFace->SolidFaceType() == Face::FaceTypePlanar)
				{
					if (OtherFace == ConnectFace)continue;
					Feature->SideFaceVector.push_back(OtherFace);
				}
				else if (OtherFace->SolidFaceType() == Face::FaceTypeBlending)
				{
					Feature->BottomCornerFaceVector.push_back(OtherFace);
				}
			}
			//这里从侧面开始搜索主凸台底角面
			for (std::vector<Face*>::size_type j = 0; j != Feature->SideFaceVector.size(); j++)
			{
				Face *EachSideFace = Feature->SideFaceVector[j];
				std::vector<Face*>CornerFaceVector;
				get_Adjacent_Faces(EachSideFace, CornerFaceVector);

				for (std::vector<Face*>::size_type t = 0; t != CornerFaceVector.size(); t++)
				{
					Face *EachCornerFace = CornerFaceVector[t];
					if (EachCornerFace->SolidFaceType() == Face::FaceTypeBlending || EachCornerFace->SolidFaceType() == Face::FaceTypeSurfaceOfRevolution)
					{
						if (Is_Face_in_lpFace(EachCornerFace, Feature->SideFaceVector) == -1 && Is_Face_in_lpFace(EachCornerFace, Feature->BottomCornerFaceVector) == -1
							&& EachCornerFace != EachFace)
						{
							Feature->BottomCornerFaceVector.push_back(EachCornerFace);
						}
					}
				}
			}
			//这里找次级凸台的顶面
			std::vector<Face*>ConnectAdFaceVector;
			get_Adjacent_Faces(ConnectFace, ConnectAdFaceVector);
			for (std::vector<Face*>::size_type j = 0; j != ConnectAdFaceVector.size(); j++)
			{
				Face *EachConnectAdFace = ConnectAdFaceVector[j];
				if (EachConnectAdFace != EachFace&&Is_Face_in_lpFace(EachConnectAdFace, Feature->SideFaceVector) == -1 && EachConnectAdFace->SolidFaceType() == Face::FaceTypePlanar)
				{
					Feature->NTopFaceVector.push_back(EachConnectAdFace);
				}
			}

			if (Feature->NTopFaceVector.size() != 1) continue;

			std::vector<Face*>NTopAdFaceVector;
			get_External_Adjacent_Faces(Feature->NTopFaceVector[0], NTopAdFaceVector);

			for (std::vector<Face*>::size_type j = 0; j != NTopAdFaceVector.size(); j++)
			{
				Face *OtherFace = NTopAdFaceVector[j];

				if (OtherFace == ConnectFace) continue;

				if (OtherFace->SolidFaceType() == Face::FaceTypeCylindrical || OtherFace->SolidFaceType() == Face::FaceTypePlanar || OtherFace->SolidFaceType() == Face::FaceTypeConical)
				{
					Feature->NSideFaceVector.push_back(OtherFace);
				}
				else if (OtherFace->SolidFaceType() == Face::FaceTypeBlending)
				{
					if (Is_Face_in_lpFace(OtherFace, Feature->BottomCornerFaceVector) != -1) continue;
					Feature->BottomCornerFaceVector.push_back(OtherFace);
				}
			}

			for (std::vector<Face*>::size_type j = 0; j != Feature->NSideFaceVector.size(); j++)
			{
				Face *EachNSideFace = Feature->NSideFaceVector[j];
				std::vector<Face*>CornerFaceVector;
				get_Adjacent_Faces(EachNSideFace, CornerFaceVector);

				for (std::vector<Face*>::size_type t = 0; t != CornerFaceVector.size(); t++)
				{
					Face *EachCornerFace = CornerFaceVector[t];
					if (EachCornerFace->SolidFaceType() == Face::FaceTypeBlending || EachCornerFace->SolidFaceType() == Face::FaceTypeSurfaceOfRevolution || EachCornerFace->SolidFaceType() == Face::FaceTypeSpherical)
					{
						if (Is_Face_in_lpFace(EachCornerFace, Feature->SideFaceVector) == -1 && Is_Face_in_lpFace(EachCornerFace, Feature->BottomCornerFaceVector) == -1
							&& EachCornerFace != EachFace&&EachCornerFace != Feature->NTopFaceVector[0] && EachCornerFace != ConnectFace&&
							Is_Face_in_lpFace(EachCornerFace, Feature->NSideFaceVector) == -1)
						{
							Feature->BottomCornerFaceVector.push_back(EachCornerFace);
						}
					}
				}
			}
			Feature_DoubleLayerBoss.push_back(Feature);//多层凸台识别完毕
			
		}
		

		else if (ConnectNum == 0)
		{
			
			//------
			/*UF_OBJ_set_color(EachFace->Tag(), 109);*/
			//------

			bool NorRight = true;
			//UF_OBJ_set_color(EachFace->Tag(),36);
			NormalBoss *Feature = new NormalBoss;
			Feature->TopFaceVector.push_back(EachFace);
			int SidefaceNum = 0;
			for (std::vector<Face*>::size_type j = 0; j != SideFaceVector.size(); j++)//顶面的邻面
			{
				Face *OtherFace = SideFaceVector[j];
				//------
				/*UF_OBJ_set_color(OtherFace->Tag(),99);*/
				//------

				try
				{
					if (OtherFace->SolidFaceType() == Face::FaceTypeSurfaceOfRevolution && abs(calcArea(workPart, EachFace) - 1644.37335) > 0.01)
					{

						/*UF_OBJ_set_color(OtherFace->Tag(), 40);*/
						NorRight = false;
						break;
					}
					/*else if(OtherFace->SolidFaceType()==Face::FaceTypeCylindrical)*/
					else if (OtherFace->SolidFaceType() == Face::FaceTypeCylindrical || OtherFace->SolidFaceType() == Face::FaceTypePlanar || OtherFace->SolidFaceType() == Face::FaceTypeConical)
					{
						//------
						/*UF_OBJ_set_color(OtherFace->Tag(),99);*/
						//------
						SidefaceNum++;
						Feature->SideFaceVector.push_back(OtherFace);
					}
					else if (OtherFace->SolidFaceType() == Face::FaceTypeBlending)//该方法使得第二层可能就出现底角面
					{
						Feature->BottomCornerFaceVector.push_back(OtherFace);
					}
				}
				catch (exception& ex)
				{
					//---- Enter your exception handling code here -----
					continue;
				}
				
			}

			if (NorRight == false)
			{
				continue;
			}

			

			//这里从侧面开始搜索底角面
			for (std::vector<Face*>::size_type j = 0; j != Feature->SideFaceVector.size(); j++)
			{
				Face *EachSideFace = Feature->SideFaceVector[j];
				std::vector<Face*>CornerFaceVector;
				get_Adjacent_Faces(EachSideFace, CornerFaceVector);//得到该片侧面的所有邻面

				for (std::vector<Face*>::size_type t = 0; t != CornerFaceVector.size(); t++)
				{
					Face *EachCornerFace = CornerFaceVector[t];
					if (EachCornerFace->SolidFaceType() == Face::FaceTypeBlending || EachCornerFace->SolidFaceType() == Face::FaceTypeSurfaceOfRevolution)
					{
						if (Is_Face_in_lpFace(EachCornerFace, Feature->SideFaceVector) == -1 && Is_Face_in_lpFace(EachCornerFace, Feature->BottomCornerFaceVector) == -1
							&& EachCornerFace != EachFace)//该邻面不在侧面列表中，也不能与已识别的底角面重复，更不能在顶面列表
						{
							//------
							/*UF_OBJ_set_color(EachCornerFace->Tag(),79);*/
							//------
							Feature->BottomCornerFaceVector.push_back(EachCornerFace);
						}
					}
				}

			}
			
			if (Feature->BottomCornerFaceVector.size() != 0 || Feature->SideFaceVector.size() == SidefaceNum)
			{
				////为含侧面凸台寻找底面
				//GetBossBottomFace(Feature->TopFaceVector, Feature->SideFaceVector, Feature->BottomCornerFaceVector, Feature->BottomFaceVector);

				Feature_NormalBoss.push_back(Feature);//含侧面凸台识别完毕
			}

			else
			{
				continue;
			}
			

		}


		//=============区分凸台内外======================
		double DirVector[3];
		DirVector[0] = _Approach_Normal.X; DirVector[1] = _Approach_Normal.Y; DirVector[2] = _Approach_Normal.Z;
		DistinguishBossOutOrIn(Feature_NormalBoss, Feature_NoSideBoss, Feature_DoubleLayerBoss, DirVector);


	}
	//for (std::vector<Face*>::size_type i = 0; i != tibuFaces.size(); i++)
	//{
	//	
	//	for (std::vector<DoubleLayerBoss*>::size_type t = 0; t != Feature_DoubleLayerBoss.size(); t++)
	//	{
	//		
	//		if (Is_Face_in_lpFace(tibuFaces[i], Feature_DoubleLayerBoss[t]->NTopFaceVector) == -1)
	//		{
	//			
	//			if (abs(calcArea(workPart, tibuFaces[i]) - 1645.3) < 0.01)
	//			{
	//				
	//				NormalBoss *Feature = new NormalBoss;
	//				Face *EachFace = tibuFaces[i];

	//				UF_OBJ_set_color(EachFace->Tag(), 110);

	//				std::vector<Face*>SideFaceVector;
	//				int SidefaceNum = 0;
	//				get_External_Adjacent_Faces(EachFace, SideFaceVector);
	//				for (std::vector<Face*>::size_type j = 0; j != SideFaceVector.size(); j++)//顶面的邻面
	//				{

	//					
	//					Face *OtherFace = SideFaceVector[j];
	//					//------
	//					/*UF_OBJ_set_color(OtherFace->Tag(),99);*/
	//					//------					
	//					/*else if(OtherFace->SolidFaceType()==Face::FaceTypeCylindrical)*/
	//					if (OtherFace->SolidFaceType() == Face::FaceTypeCylindrical || OtherFace->SolidFaceType() == Face::FaceTypePlanar || OtherFace->SolidFaceType() == Face::FaceTypeConical)
	//					{
	//						//------
	//						/*UF_OBJ_set_color(OtherFace->Tag(),99);*/
	//						//------
	//						
	//						Feature->SideFaceVector.push_back(OtherFace);
	//						SidefaceNum++;
	//					}
	//					else if (OtherFace->SolidFaceType() == Face::FaceTypeBlending)//该方法使得第二层可能就出现底角面
	//					{
	//						Feature->BottomCornerFaceVector.push_back(OtherFace);
	//					}
	//				}

	//				//for (std::vector<Face*>::size_type j = 0; j != Feature->SideFaceVector.size(); j++)
	//				//{
	//				//	
	//				//	Face *EachSideFace = Feature->SideFaceVector[j];
	//				//	std::vector<Face*>CornerFaceVector;
	//				//	get_Adjacent_Faces(EachSideFace, CornerFaceVector);//得到该片侧面的所有邻面

	//				//	for (std::vector<Face*>::size_type t = 0; t != CornerFaceVector.size(); t++)
	//				//	{
	//				//		Face *EachCornerFace = CornerFaceVector[t];
	//				//		if (EachCornerFace->SolidFaceType() == Face::FaceTypeBlending || EachCornerFace->SolidFaceType() == Face::FaceTypeSurfaceOfRevolution)
	//				//		{
	//				//			if (Is_Face_in_lpFace(EachCornerFace, Feature->SideFaceVector) == -1 && Is_Face_in_lpFace(EachCornerFace, Feature->BottomCornerFaceVector) == -1
	//				//				&& EachCornerFace != EachFace)//该邻面不在侧面列表中，也不能与已识别的底角面重复，更不能在顶面列表
	//				//			{
	//				//				//------
	//				//				/*UF_OBJ_set_color(EachCornerFace->Tag(),79);*/
	//				//				//------
	//				//				Feature->BottomCornerFaceVector.push_back(EachCornerFace);
	//				//			}
	//				//		}
	//				//	}

	//				//}
	//				//if (Feature->BottomCornerFaceVector.size() != 0 || Feature->SideFaceVector.size() == SidefaceNum)
	//				//{
	//				//	////为含侧面凸台寻找底面
	//				//	//GetBossBottomFace(Feature->TopFaceVector, Feature->SideFaceVector, Feature->BottomCornerFaceVector, Feature->BottomFaceVector);

	//				//	Feature_NormalBoss.push_back(Feature);//含侧面凸台识别完毕
	//				//}

	//			}
	//		}
	//	}

	//	

	//	double DirVector[3];
	//	DirVector[0] = _Approach_Normal.X; DirVector[1] = _Approach_Normal.Y; DirVector[2] = _Approach_Normal.Z;
	//	DistinguishBossOutOrIn(Feature_NormalBoss, Feature_NoSideBoss, Feature_DoubleLayerBoss, DirVector);
	//}

}

//得到凸台底面
//-------------------------基本思想是：与底角面接触的都是底面，以及前面直接接触侧面的非底角面。   //需改：有的凸台底角面会接触到非底面
void GetBossBottomFace(std::vector<Face*> TopFaceVector, std::vector<Face*> SideFaceVector, std::vector<Face*> BottomCornerFaceVector, std::vector<Face*>& BottomFaceVector)
{
	for (std::vector<Face*>::size_type i = 0; i != BottomCornerFaceVector.size(); i++)
	{
		Face* EachBottomCornerFace = BottomCornerFaceVector[i];

		std::vector<Face*> AdjacentFaces;
		get_Adjacent_Faces(EachBottomCornerFace, AdjacentFaces);

		for (std::vector<Face*>::size_type j = 0; j != AdjacentFaces.size(); j++)
		{
			Face* EachAdjacentFace = AdjacentFaces[j];
			if (Is_Face_in_lpFace(EachAdjacentFace, TopFaceVector) == -1 &&
				Is_Face_in_lpFace(EachAdjacentFace, SideFaceVector) == -1 &&
				Is_Face_in_lpFace(EachAdjacentFace, BottomCornerFaceVector) == -1 &&
				Is_Face_in_lpFace(EachAdjacentFace, BottomFaceVector) == -1)
			{
				BottomFaceVector.push_back(EachAdjacentFace);
			}
		}
	}
}


//轴向孔种子面识别
void DirectionMillRecognition(std::vector<Face*>AllFaces, Face *BeginFace, Face* BottomPlaneFace, Face* TopPlaneFace,
	std::vector<Face*> ParallelPlaneFace, std::vector<Face*>&LeftSealHole_FaceVector
	, std::vector<Face*>&SealFace_DirectionNormalHole, std::vector<Face*>&SealFace_DirectionRightHole
	, std::vector<Face*>&SealFace_DirectionBlindHole)

{
	//===============================DEFINE PROGRESS Begin===================================================================
	//char *library_name = "D:\\ug10\\UGII\\libdisp.dll";
	//typedef void(*create_progress_bar)(int v1, bool v2, long *v3);//定义传参
	//create_progress_bar MT_create_progress_bar = NULL;
	//UF_load_library(library_name, "?MT_create_progress_bar@@YA_NH_NPEAJ@Z", (UF_load_f_p_t *)&MT_create_progress_bar);
	//typedef void(*set_progress_pos)(long *v1, int v2);//定义传参
	//set_progress_pos MT_set_progress_pos = NULL;
	//UF_load_library(library_name, "?MT_set_progress_pos@@YAXPEAJH@Z", (UF_load_f_p_t *)&MT_set_progress_pos);
	//typedef void(*show_progress_bar)(long *v1);//定义传参
	//show_progress_bar MT_show_progress_bar = NULL;
	//UF_load_library(library_name, "?MT_show_progress_bar@@YAXPEAJ@Z", (UF_load_f_p_t *)&MT_show_progress_bar);
	//typedef void(*set_progress_range)(long *v1, int v2, int v3);//定义传参
	//set_progress_range MT_set_progress_range = NULL;
	//UF_load_library(library_name, "?MT_set_progress_range@@YAXPEAJHH@Z", (UF_load_f_p_t *)&MT_set_progress_range);
	//typedef __int64(*ask_progress_cue_context)(void);//定义传参
	//ask_progress_cue_context MT_ask_progress_cue_context = NULL;
	//UF_load_library(library_name, "?MT_ask_progress_cue_context@@YAHXZ", (UF_load_f_p_t *)&MT_ask_progress_cue_context);
	//typedef __int64(*delete_progress_bar)(long *v1);//定义传参
	//delete_progress_bar MT_delete_progress_bar = NULL;
	//UF_load_library(library_name, "?MT_delete_progress_bar@@YAXPEAJ@Z", (UF_load_f_p_t *)&MT_delete_progress_bar);
	//typedef __int64(*set_progress_text)(long *v1, char *v2, bool v3);//定义传参
	//set_progress_text MT_set_progress_text = NULL;
	//UF_load_library(library_name, "?MT_set_progress_text@@YAXPEAJPEAD_N@Z", (UF_load_f_p_t *)&MT_set_progress_text);
	//if (MT_ask_progress_cue_context == NULL || MT_create_progress_bar == NULL || MT_show_progress_bar == NULL
	//	|| MT_set_progress_text == NULL || MT_set_progress_range == NULL || MT_set_progress_pos == NULL
	//	|| MT_delete_progress_bar == NULL)
	//{
	//	uc1601("进度条报错提示", 1);
	//	return;
	//}

	//__int64 cc = MT_ask_progress_cue_context();
	//long aa = 0;
	//MT_create_progress_bar(cc, true, &aa);//true和false控制是否显示百分比数字
	//MT_show_progress_bar(&aa);
	//MT_set_progress_text(&aa, "Loading", true);//此处用中文好像不显示

	//int num0=AllFaces.size()-1;
	//MT_set_progress_range(&aa, 0, num0);
	//int NowNum=0;
	//===============================DEFINE PROGRESS END===================================================================
	//第一步筛选出合适的种子面
	std::vector<NXOpen::Face*> seal_FaceVector;
	std::vector<NXOpen::Face*> sealdirection_FaceVector;
	//int Begin_type=0;       //判断面类型
	//int Begin_norm_dir=0;   //1=外R，-1=内R
	//double Begin_point[3];  //轴中心 点
	//double Begin_dir[3];    //轴方向
	//double Begin_box[6];    //极点坐标
	//double Begin_radius;    //半径 圆锥=最小半径 + 最大半径 /2
	//double Begin_rad_data;
	//UF_MODL_ask_face_data (BeginFace->Tag(),&Begin_type,Begin_point,Begin_dir,Begin_box,&Begin_radius,&Begin_rad_data,&Begin_norm_dir);

	Vector3d Normal_Vector;
	//Normal_Vector.X=Begin_dir[0];
	//Normal_Vector.Y=Begin_dir[1];
	//Normal_Vector.Z=Begin_dir[2];

	

	get_MainNormal_fr_plane(BeginFace, Normal_Vector);
	for (std::vector<Face*>::size_type i = 0; i != AllFaces.size(); i++)
	{
		/*MT_set_progress_pos(&aa, NowNum++);*/
		/*UF_UI_set_status("轴向孔特征识别");*/
		Face *EachFace = AllFaces[i];

		if (EachFace->SolidFaceType() == Face::FaceTypeCylindrical)
		{
			int type = 0;       //判断面类型
			int norm_dir = 0;   //1=外R，-1=内R
			double point[3];  //轴中心 点
			double dir[3];    //轴方向
			double box[6];    //极点坐标
			double radius;    //半径 圆锥=最小半径 + 最大半径 /2
			double rad_data;

			UF_MODL_ask_face_data(EachFace->Tag(), &type, point, dir, box, &radius, &rad_data, &norm_dir);
			std::vector<Edge*>EachFace_EdgeVector;
			EachFace_EdgeVector = EachFace->GetEdges();

			if (radius<35 && norm_dir == -1 && EachFace_EdgeVector.size()<20) //筛选出了边少于4的种子面
			{
				seal_FaceVector.push_back(EachFace);
				//UF_DISP_set_highlight(EachFace->Tag(),1);//TEST OK
			}
			else
			{
				continue;
			}
			Vector3d Each_Vector(dir[0], dir[1], dir[2]);
			//Vector3d Each_Vector;			
			//Each_Vector.X=dir[0];Each_Vector.Y=dir[1];Each_Vector.Z=dir[2];

			double Angle = get_Angle_Two_vector3d(Normal_Vector, Each_Vector);
			Angle = Angle / PI * 180;
			if (Angle<1 || Angle>179)//选择正确主轴方向的孔
			{
				sealdirection_FaceVector.push_back(EachFace);
				//UF_DISP_set_highlight(EachFace->Tag(),1);//TEST OK 在其中一个零件中出现位置问题
			}
			else
			{
				LeftSealHole_FaceVector.push_back(EachFace);//剩余的面作为下一类型孔特征的种子面
			}
		}
	}



	for (std::vector<Face*>::size_type i = 0; i != sealdirection_FaceVector.size(); i++)
	{
		Face *Each_Face = sealdirection_FaceVector[i];

		std::vector<Face*>EachAd_FaceVector;
		get_Adjacent_Faces(Each_Face, EachAd_FaceVector);
		if (EachAd_FaceVector.size() != 2)
		{
			continue;
		}

		if (EachAd_FaceVector[0]->Tag() == TopPlaneFace->Tag())
		{
			if (Is_Face_in_lpFace(EachAd_FaceVector[1], ParallelPlaneFace) != -1)
			{
				SealFace_DirectionNormalHole.push_back(Each_Face);
			}
			else
			{
				SealFace_DirectionBlindHole.push_back(Each_Face);
			}

		}

		else if (EachAd_FaceVector[1]->Tag() == TopPlaneFace->Tag())
		{
			if (Is_Face_in_lpFace(EachAd_FaceVector[0], ParallelPlaneFace) != -1)
			{
				SealFace_DirectionNormalHole.push_back(Each_Face);
			}
			else
			{
				SealFace_DirectionBlindHole.push_back(Each_Face);
			}

		}
		else if (EachAd_FaceVector[0]->Tag() == BottomPlaneFace->Tag() && Is_Face_in_lpFace(EachAd_FaceVector[1], ParallelPlaneFace) != -1)
		{
			SealFace_DirectionNormalHole.push_back(Each_Face);
		}
		else if (EachAd_FaceVector[1]->Tag() == BottomPlaneFace->Tag() && Is_Face_in_lpFace(EachAd_FaceVector[0], ParallelPlaneFace) != -1)
		{
			SealFace_DirectionNormalHole.push_back(Each_Face);
		}
		else if (Is_Face_in_lpFace(EachAd_FaceVector[0], ParallelPlaneFace) != -1 && EachAd_FaceVector[1]->SolidFaceType() == Face::FaceTypeConical)
		{
			SealFace_DirectionRightHole.push_back(Each_Face);
		}
		else if (Is_Face_in_lpFace(EachAd_FaceVector[1], ParallelPlaneFace) != -1 && EachAd_FaceVector[0]->SolidFaceType() == Face::FaceTypeConical)
		{
			SealFace_DirectionRightHole.push_back(Each_Face);
		}

		//if(EachAd_FaceVector[0]->SolidFaceType()==Face::FaceTypePlanar&&EachAd_FaceVector[1]->SolidFaceType()==Face::FaceTypePlanar)
		//{
		//	int type=0,type1=0;       //判断面类型
		//	int norm_dir=0,norm_dir1=0;   //-1=外R，0=内R
		//	double point[3],point1[3];  //轴中心 点
		//	double dir[3],dir1[3];    //轴方向
		//	double box[6],box1[6];    //极点坐标
		//	double radius,radius1;    //半径 圆锥=最小半径 + 最大半径 /2
		//	double rad_data,rad_data1;
		//	Face*TopFace;Face*BottomFace;

		//	UF_MODL_ask_face_data (EachAd_FaceVector[0]->Tag(),&type,point,dir,box,&radius,&rad_data,&norm_dir);
		//	UF_MODL_ask_face_data (EachAd_FaceVector[1]->Tag(),&type1,point1,dir1,box1,&radius1,&rad_data1,&norm_dir1);
		//	if(fabs(point[0])>fabs(point1[0]))//根据X大小判断上下
		//	{
		//		TopFace=EachAd_FaceVector[1];
		//		BottomFace=EachAd_FaceVector[0];
		//	}
		//	else
		//	{
		//		TopFace=EachAd_FaceVector[0];
		//		BottomFace=EachAd_FaceVector[1];
		//	}

		//	std::vector<Edge*>EdgeVector,EdgeVector1;
		//	EdgeVector=BottomFace->GetEdges();
		//	EdgeVector1=TopFace->GetEdges();
		//	if(EdgeVector.size()==1&&EdgeVector1.size()>3)//底面边为1个，说明盲孔
		//	{
		//		//UF_DISP_set_highlight(Each_Face->Tag(),1);//TEST ok
		//		SealFace_DirectionBlindHole.push_back(Each_Face);
		//	}
		//	else if (EdgeVector.size()>3&&EdgeVector1.size()>3)//通孔
		//	{
		//		if(Is_Face_in_lpFace(Each_Face,SealFace_DirectionNromalHole)==-1)
		//		{
		//			//UF_DISP_set_highlight(Each_Face->Tag(),1);//TEST ok
		//			SealFace_DirectionNromalHole.push_back(Each_Face); 
		//		}
		//	}

		//}
		//else//这里只剩下了倒角通孔(这里以后需要修改，可以直接在这里添加限制条件)
		//{
		//	//UF_DISP_set_highlight(Each_Face->Tag(),1);
		//	if(Is_Face_in_lpFace(Each_Face,SealFace_DirectionRightHole)==-1)
		//	{
		//		SealFace_DirectionRightHole.push_back(Each_Face);
		//	}
		//}
	}
	//MT_delete_progress_bar(&aa);//删除进度条
	//UF_unload_library(library_name);

	OrderDirectionHole(SealFace_DirectionBlindHole, BeginFace);
	OrderDirectionHole(SealFace_DirectionNormalHole, BeginFace);
	OrderDirectionHole(SealFace_DirectionRightHole, BeginFace);
}

//构建轴向孔特征
void CreateDirectionMillFeature(Face* BottomPlaneFace, Face* TopPlaneFace,
	std::vector<Face*> ParallelPlaneFace, std::vector<Face*>SealFace_DirectionNormalHole, std::vector<Face*>SealFace_DirectionRightHole,
	std::vector<Face*>SealFace_DirectionBlindHole,
	std::vector<DirectionNormalHole*>&Feature_DirectionNormalHole,//普通通孔
	std::vector<DirectionRightHole*>&Feature_DirectionRightHole,//倒斜角通孔
	std::vector<DirectionBlindHole*>&Feature_DirectionBlindHole)//盲孔
{
	//===============================DEFINE PROGRESS Begin===================================================================
	//char *library_name = "D:\\ug10\\UGII\\libdisp.dll";
	//typedef void(*create_progress_bar)(int v1, bool v2, long *v3);//定义传参
	//create_progress_bar MT_create_progress_bar = NULL;
	//UF_load_library(library_name, "?MT_create_progress_bar@@YA_NH_NPEAJ@Z", (UF_load_f_p_t *)&MT_create_progress_bar);
	//typedef void(*set_progress_pos)(long *v1, int v2);//定义传参
	//set_progress_pos MT_set_progress_pos = NULL;
	//UF_load_library(library_name, "?MT_set_progress_pos@@YAXPEAJH@Z", (UF_load_f_p_t *)&MT_set_progress_pos);
	//typedef void(*show_progress_bar)(long *v1);//定义传参
	//show_progress_bar MT_show_progress_bar = NULL;
	//UF_load_library(library_name, "?MT_show_progress_bar@@YAXPEAJ@Z", (UF_load_f_p_t *)&MT_show_progress_bar);
	//typedef void(*set_progress_range)(long *v1, int v2, int v3);//定义传参
	//set_progress_range MT_set_progress_range = NULL;
	//UF_load_library(library_name, "?MT_set_progress_range@@YAXPEAJHH@Z", (UF_load_f_p_t *)&MT_set_progress_range);
	//typedef __int64(*ask_progress_cue_context)(void);//定义传参
	//ask_progress_cue_context MT_ask_progress_cue_context = NULL;
	//UF_load_library(library_name, "?MT_ask_progress_cue_context@@YAHXZ", (UF_load_f_p_t *)&MT_ask_progress_cue_context);
	//typedef __int64(*delete_progress_bar)(long *v1);//定义传参
	//delete_progress_bar MT_delete_progress_bar = NULL;
	//UF_load_library(library_name, "?MT_delete_progress_bar@@YAXPEAJ@Z", (UF_load_f_p_t *)&MT_delete_progress_bar);
	//typedef __int64(*set_progress_text)(long *v1, char *v2, bool v3);//定义传参
	//set_progress_text MT_set_progress_text = NULL;
	//UF_load_library(library_name, "?MT_set_progress_text@@YAXPEAJPEAD_N@Z", (UF_load_f_p_t *)&MT_set_progress_text);
	//if (MT_ask_progress_cue_context == NULL || MT_create_progress_bar == NULL || MT_show_progress_bar == NULL
	//	|| MT_set_progress_text == NULL || MT_set_progress_range == NULL || MT_set_progress_pos == NULL
	//	|| MT_delete_progress_bar == NULL)
	//{
	//	uc1601("进度条报错提示", 1);
	//	return;
	//}

	//__int64 cc = MT_ask_progress_cue_context();
	//long aa = 0;
	//MT_create_progress_bar(cc, true, &aa);//true和false控制是否显示百分比数字
	//MT_show_progress_bar(&aa);
	//MT_set_progress_text(&aa, "Loading", true);//此处用中文好像不显示
	//int num0=SealFace_DirectionNromalHole.size()+  SealFace_DirectionRightHole.size()+  SealFace_DirectionBlindHole.size()-3;
	//MT_set_progress_range(&aa, 0, num0);
	//===============================DEFINE PROGRESS END===================================================================

	//第一步构建普通通孔特征
	for (std::vector<Face*>::size_type i = 0; i != SealFace_DirectionNormalHole.size(); i++)
	{
		/*MT_set_progress_pos(&aa, i);*/
		/*UF_UI_set_status("孔特征");*/
		Face*EachFace;
		EachFace = SealFace_DirectionNormalHole[i];
		std::vector<Face*>EachAd_FaceVector;
		get_Adjacent_Faces(EachFace, EachAd_FaceVector);
		if (EachAd_FaceVector.size() != 2)
		{
			uc1601("轴向普通通孔创建失败", 1);
			continue;
		}
		//不能用BottomFace->Tag()，否则出错
		Face*TopFace; Face*BottomFace;
		if (EachAd_FaceVector[0]->Tag() == TopPlaneFace->Tag() && Is_Face_in_lpFace(EachAd_FaceVector[1], ParallelPlaneFace) != -1)
		{
			TopFace = EachAd_FaceVector[0];
			BottomFace = EachAd_FaceVector[1];
		}
		else
		{
			TopFace = EachAd_FaceVector[1];
			BottomFace = EachAd_FaceVector[0];
		}

		DirectionNormalHole*Feature = new DirectionNormalHole;
		Feature->TopFaceVector.push_back(TopFace);
		Feature->BottomFaceVector.push_back(BottomFace);
		Feature->InWallVector.push_back(EachFace);
		Feature_DirectionNormalHole.push_back(Feature);//test  ok
	}

	//第二步构建轴向倒角通孔特征
	for (std::vector<Face*>::size_type i = 0; i != SealFace_DirectionRightHole.size(); i++)
	{
		//MT_set_progress_pos(&aa, i+SealFace_DirectionNromalHole.size()-1);
		Face*EachFace;
		EachFace = SealFace_DirectionRightHole[i];
		std::vector<Face*>EachAd_FaceVector;
		get_Adjacent_Faces(EachFace, EachAd_FaceVector);
		if (EachAd_FaceVector.size() != 2)
		{
			uc1601("轴向倒斜角通孔创建失败", 1);
			continue;
		}
		Face*RightFace;
		Face*TopFace; Face*BottomFace;
		//没有底面 BottomPlaneFace
		if (Is_Face_in_lpFace(EachAd_FaceVector[0], ParallelPlaneFace) != -1 && EachAd_FaceVector[1]->SolidFaceType() == Face::FaceTypeConical)
		{
			RightFace = EachAd_FaceVector[1];
			BottomFace = EachAd_FaceVector[0];
		}
		else if (Is_Face_in_lpFace(EachAd_FaceVector[1], ParallelPlaneFace) != -1 && EachAd_FaceVector[0]->SolidFaceType() == Face::FaceTypeConical)
		{
			RightFace = EachAd_FaceVector[0];
			BottomFace = EachAd_FaceVector[1];
		}

		std::vector<Face*>RightAd_FaceVector;
		get_Adjacent_Faces(RightFace, RightAd_FaceVector);
		if (RightAd_FaceVector[0]->Tag() == TopPlaneFace->Tag())
		{
			TopFace = RightAd_FaceVector[0];
		}
		else if (RightAd_FaceVector[1]->Tag() == TopPlaneFace->Tag())
		{
			TopFace = RightAd_FaceVector[1];
		}

		DirectionRightHole *Feature = new DirectionRightHole;
		Feature->TopFaceVector.push_back(TopFace);
		Feature->RightVector.push_back(RightFace);
		Feature->InWallVector.push_back(EachFace);
		Feature->BottomFaceVector.push_back(BottomFace);
		Feature_DirectionRightHole.push_back(Feature);//test ok
	}

	//第三步构建轴向盲孔特征
	for (std::vector<Face*>::size_type i = 0; i != SealFace_DirectionBlindHole.size(); i++)
	{
		//MT_set_progress_pos(&aa, i+SealFace_DirectionNromalHole.size()+SealFace_DirectionRightHole.size()-2);
		Face*EachFace;
		EachFace = SealFace_DirectionBlindHole[i];
		std::vector<Face*>EachAd_FaceVector;
		get_Adjacent_Faces(EachFace, EachAd_FaceVector);
		if (EachAd_FaceVector.size() != 2)
		{
			uc1601("轴向盲孔创建失败", 1);
			continue;
		}

		Face*TopFace; Face*BottomFace;
		if (EachAd_FaceVector[0]->Tag() == TopPlaneFace->Tag() && Is_Face_in_lpFace(EachAd_FaceVector[1], ParallelPlaneFace) == -1)
		{
			TopFace = EachAd_FaceVector[0];
			BottomFace = EachAd_FaceVector[1];
		}
		else if (EachAd_FaceVector[1] == TopPlaneFace && Is_Face_in_lpFace(EachAd_FaceVector[0], ParallelPlaneFace) == -1)
		{
			TopFace = EachAd_FaceVector[1];
			BottomFace = EachAd_FaceVector[0];
		}

		DirectionBlindHole *Feature = new DirectionBlindHole;
		Feature->TopFaceVector.push_back(TopFace);
		Feature->InWallVector.push_back(EachFace);
		Feature->BottomFaceVector.push_back(BottomFace);
		Feature_DirectionBlindHole.push_back(Feature);//test ok
	}
	//MT_delete_progress_bar(&aa);//删除进度条
	//UF_unload_library(library_name);
}

//---------------------------------31新模型轴向孔识别---------------------------------
void DirectionMillRecognition_31(
    const std::vector<NXOpen::Face*>& AllFaces,
    NXOpen::Vector3d _Approach_Normal,
    std::vector<NXOpen::Face*>& NonDirectionCylinderFaceVector_31,
    std::vector<NXOpen::Face*>& SealFace_DirectionStepThroughHole_31,
    std::vector<NXOpen::Face*>& SealFace_DirectionLongRoundThroughHole_31,
    std::vector<NXOpen::Face*>& SealFace_DirectionRoundBottomBlindHole_31,
    std::vector<NXOpen::Face*>& SealFace_DirectionBlindHole_31
)
{
	//第一步：筛选轴向与非轴向圆柱面。
	std::vector<NXOpen::Face*> seal_FaceVector;
	std::vector<NXOpen::Face*> sealdirection_FaceVector;

	for (std::vector<Face*>::size_type i = 0; i != AllFaces.size(); i++)
	{
		Face *EachFace = AllFaces[i];

		if (EachFace->SolidFaceType() == Face::FaceTypeCylindrical)
		{
			int type = 0;
			int norm_dir = 0;
			double point[3];
			double dir[3];
			double box[6];
			double radius;
			double rad_data;

			UF_MODL_ask_face_data(EachFace->Tag(), &type, point, dir, box, &radius, &rad_data, &norm_dir);
			std::vector<Edge*>EachFace_EdgeVector;
			EachFace_EdgeVector = EachFace->GetEdges();

			if (radius < 35 && norm_dir == -1 && EachFace_EdgeVector.size() < 20)
			{
				seal_FaceVector.push_back(EachFace);
			}
			else
			{
				continue;
			}

			Vector3d Each_Vector(dir[0], dir[1], dir[2]);

			double Angle = get_Angle_Two_vector3d(_Approach_Normal, Each_Vector);
			Angle = Angle / PI * 180;
			if (Angle<1 || Angle>179)//选择正确主轴方向的孔
			{
				sealdirection_FaceVector.push_back(EachFace);
			}
			else
			{
				NonDirectionCylinderFaceVector_31.push_back(EachFace);//保存非轴向圆柱面，供壁面孔识别使用。
			}
		}
	}

	RemoveDplicateFace(sealdirection_FaceVector);
	RemoveDplicateFace(NonDirectionCylinderFaceVector_31);

	//第二步：识别轴向阶梯通孔。
	std::vector<NXOpen::Face*> UsedDirectionFaceVector;

	for (std::vector<Face*>::size_type i = 0; i != sealdirection_FaceVector.size(); i++)
	{
		Face *EachFace = sealdirection_FaceVector[i];

		//跳过已经被前序特征使用的圆柱面。
		if (Is_Face_in_lpFace(EachFace, UsedDirectionFaceVector) != -1)
		{
			continue;
		}

		//种子面必须包含完整圆边。
		if (Get_FullCircle_Num1(EachFace) < 2)
		{
			continue;
		}

		std::vector<Face*> EachAd_FaceVector;
		get_Adjacent_Faces(EachFace, EachAd_FaceVector);

		bool IsFindStepThroughHole = false;

		for (std::vector<Face*>::size_type j = 0; j != EachAd_FaceVector.size(); j++)
		{
			Face *EachPlanerFace = EachAd_FaceVector[j];

			if (EachPlanerFace->SolidFaceType() != Face::FaceTypePlanar)
			{
				continue;
			}

			//从相邻平面继续寻找下一层圆柱面。
			std::vector<Face*> PlanerAd_FaceVector;
			get_Adjacent_Faces(EachPlanerFace, PlanerAd_FaceVector);

			Face *OtherCylinderFace = NULL;

			for (std::vector<Face*>::size_type k = 0; k != PlanerAd_FaceVector.size(); k++)
			{
				Face *CandidateFace = PlanerAd_FaceVector[k];

				if (CandidateFace == EachFace)
				{
					continue;
				}

				if (CandidateFace->SolidFaceType() != Face::FaceTypeCylindrical)
				{
					continue;
				}

				if (Is_Face_in_lpFace(CandidateFace, sealdirection_FaceVector) == -1)
				{
					continue;
				}

				if (Is_Face_in_lpFace(CandidateFace, UsedDirectionFaceVector) != -1)
				{
					continue;
				}

				if (Get_FullCircle_Num1(CandidateFace) < 2)
				{
					continue;
				}

				//判断两个圆柱面是否同轴。
				{
					int type1 = 0, norm_dir1 = 0;
					double point1[3], dir1[3], box1[6], radius1, rad_data1;
					UF_MODL_ask_face_data(EachFace->Tag(), &type1, point1, dir1, box1, &radius1, &rad_data1, &norm_dir1);

					int type2 = 0, norm_dir2 = 0;
					double point2[3], dir2[3], box2[6], radius2, rad_data2;
					UF_MODL_ask_face_data(CandidateFace->Tag(), &type2, point2, dir2, box2, &radius2, &rad_data2, &norm_dir2);

					Vector3d Dir1(dir1[0], dir1[1], dir1[2]);
					Vector3d Dir2(dir2[0], dir2[1], dir2[2]);

					double AxisAngle = get_Angle_Two_vector3d(Dir1, Dir2);
					AxisAngle = AxisAngle / PI * 180;

					if (AxisAngle < 1 || AxisAngle > 179)//轴线方向平行或反向平行
					{
						//计算两条轴线之间的距离。
						Vector3d Delta(point2[0] - point1[0], point2[1] - point1[1], point2[2] - point1[2]);
						Vector3d Cross(Delta.Y * Dir1.Z - Delta.Z * Dir1.Y,
						               Delta.Z * Dir1.X - Delta.X * Dir1.Z,
						               Delta.X * Dir1.Y - Delta.Y * Dir1.X);
						double DirLength = sqrt(Dir1.X * Dir1.X + Dir1.Y * Dir1.Y + Dir1.Z * Dir1.Z);
						double CrossLength = sqrt(Cross.X * Cross.X + Cross.Y * Cross.Y + Cross.Z * Cross.Z);
						double AxisDistance = CrossLength / DirLength;

						if (AxisDistance < 0.01 && fabs(radius1 - radius2) > 0.01)//同轴且半径不同
						{
							//确认两层圆柱面组成阶梯通孔。
							std::vector<Face*> EachFaceAd_FaceVector;
							get_Adjacent_Faces(EachFace, EachFaceAd_FaceVector);

							std::vector<Face*> CandidateAd_FaceVector;
							get_Adjacent_Faces(CandidateFace, CandidateAd_FaceVector);

							Face *EndFace1 = NULL;
							Face *EndFace2 = NULL;

							for (std::vector<Face*>::size_type m = 0; m != EachFaceAd_FaceVector.size(); m++)
							{
								Face *AdjFace = EachFaceAd_FaceVector[m];
								if (AdjFace != EachPlanerFace && AdjFace->SolidFaceType() == Face::FaceTypePlanar)
								{
									EndFace1 = AdjFace;
									break;
								}
							}

							for (std::vector<Face*>::size_type m = 0; m != CandidateAd_FaceVector.size(); m++)
							{
								Face *AdjFace = CandidateAd_FaceVector[m];
								if (AdjFace != EachPlanerFace && AdjFace->SolidFaceType() == Face::FaceTypePlanar)
								{
									EndFace2 = AdjFace;
									break;
								}
							}

							if (EndFace1 != NULL && EndFace2 != NULL && EndFace1 != EndFace2 && EndFace1 != EachPlanerFace && EndFace2 != EachPlanerFace)
							{
								SealFace_DirectionStepThroughHole_31.push_back(EachFace);
								UsedDirectionFaceVector.push_back(EachFace);
								UsedDirectionFaceVector.push_back(CandidateFace);
								IsFindStepThroughHole = true;
								break;
							}
						}
					}
				}

				if (OtherCylinderFace == NULL)
				{
					OtherCylinderFace = CandidateFace;
				}
			}

			if (IsFindStepThroughHole)
			{
				break;
			}
		}
	}

	RemoveDplicateFace(SealFace_DirectionStepThroughHole_31);
	RemoveDplicateFace(UsedDirectionFaceVector);

	//第三步：识别轴向长圆通孔。
	for (std::vector<Face*>::size_type i = 0; i != sealdirection_FaceVector.size(); i++)
	{
		Face *EachFace = sealdirection_FaceVector[i];

		//跳过已经被前序特征使用的圆柱面。
		if (Is_Face_in_lpFace(EachFace, UsedDirectionFaceVector) != -1)
		{
			continue;
		}

		//种子圆柱面不能包含完整圆边。
		if (Get_FullCircle_Num1(EachFace) != 0)
		{
			continue;
		}

		std::vector<Face*> EachAd_FaceVector;
		get_Adjacent_Faces(EachFace, EachAd_FaceVector);

		//查找与种子面通过直线公共边连接的平面。
		std::vector<NXOpen::Face*> CommonPlanerFaceVector;

		for (std::vector<Face*>::size_type j = 0; j != EachAd_FaceVector.size(); j++)
		{
			Face *AdjFace = EachAd_FaceVector[j];

			if (AdjFace->SolidFaceType() != Face::FaceTypePlanar)
			{
				continue;
			}

			//获取两个面的公共边。
			std::vector<Edge*> Corporate_EdgeVector;
			GetEdge_From_TwoFaces(EachFace, AdjFace, Corporate_EdgeVector);

			//检查公共边中是否存在直线边。
			bool HasLinearEdge = false;
			for (std::vector<Edge*>::size_type k = 0; k != Corporate_EdgeVector.size(); k++)
			{
				int edge_type;
				UF_MODL_ask_edge_type(Corporate_EdgeVector[k]->Tag(), &edge_type);
				if (edge_type == UF_MODL_LINEAR_EDGE)
				{
					HasLinearEdge = true;
					break;
				}
			}

			if (HasLinearEdge)
			{
				CommonPlanerFaceVector.push_back(AdjFace);
			}
		}

		RemoveDplicateFace(CommonPlanerFaceVector);

		//必须恰好找到两个平面。
		if (CommonPlanerFaceVector.size() != 2)
		{
			continue;
		}

		Face *PlanerFace1 = CommonPlanerFaceVector[0];
		Face *PlanerFace2 = CommonPlanerFaceVector[1];

		//获取两个平面的相邻面集合。
		std::vector<Face*> Planer1Ad_FaceVector;
		std::vector<Face*> Planer2Ad_FaceVector;
		get_Adjacent_Faces(PlanerFace1, Planer1Ad_FaceVector);
		get_Adjacent_Faces(PlanerFace2, Planer2Ad_FaceVector);

		//在公共相邻面中寻找第二个圆柱面。
		std::vector<NXOpen::Face*> OtherCylinderFaceVector;

		for (std::vector<Face*>::size_type j = 0; j != Planer1Ad_FaceVector.size(); j++)
		{
			Face *CandidateFace = Planer1Ad_FaceVector[j];

			//候选面必须同时与两个平面相邻。
			if (Is_Face_in_lpFace(CandidateFace, Planer2Ad_FaceVector) == -1)
			{
				continue;
			}

			//排除当前种子面。
			if (CandidateFace == EachFace)
			{
				continue;
			}

			//候选面必须是圆柱面。
			if (CandidateFace->SolidFaceType() != Face::FaceTypeCylindrical)
			{
				continue;
			}

			//候选面必须属于轴向圆柱面集合。
			if (Is_Face_in_lpFace(CandidateFace, sealdirection_FaceVector) == -1)
			{
				continue;
			}

			//候选面不能已被其他特征使用。
			if (Is_Face_in_lpFace(CandidateFace, UsedDirectionFaceVector) != -1)
			{
				continue;
			}

			//候选圆柱面不能包含完整圆边。
			if (Get_FullCircle_Num1(CandidateFace) != 0)
			{
				continue;
			}

			//候选圆柱面必须通过直线公共边连接两个平面。
			std::vector<Edge*> CorEdges1;
			std::vector<Edge*> CorEdges2;
			GetEdge_From_TwoFaces(CandidateFace, PlanerFace1, CorEdges1);
			GetEdge_From_TwoFaces(CandidateFace, PlanerFace2, CorEdges2);

			bool HasLinear1 = false;
			for (std::vector<Edge*>::size_type k = 0; k != CorEdges1.size(); k++)
			{
				int edge_type;
				UF_MODL_ask_edge_type(CorEdges1[k]->Tag(), &edge_type);
				if (edge_type == UF_MODL_LINEAR_EDGE)
				{
					HasLinear1 = true;
					break;
				}
			}

			bool HasLinear2 = false;
			for (std::vector<Edge*>::size_type k = 0; k != CorEdges2.size(); k++)
			{
				int edge_type;
				UF_MODL_ask_edge_type(CorEdges2[k]->Tag(), &edge_type);
				if (edge_type == UF_MODL_LINEAR_EDGE)
				{
					HasLinear2 = true;
					break;
				}
			}

			if (HasLinear1 && HasLinear2)
			{
				OtherCylinderFaceVector.push_back(CandidateFace);
			}
		}

		RemoveDplicateFace(OtherCylinderFaceVector);

		//必须恰好找到一个第二圆柱面。
		if (OtherCylinderFaceVector.size() != 1)
		{
			continue;
		}

		Face *OtherCylinderFace = OtherCylinderFaceVector[0];

		SealFace_DirectionLongRoundThroughHole_31.push_back(EachFace);
		UsedDirectionFaceVector.push_back(EachFace);
		UsedDirectionFaceVector.push_back(OtherCylinderFace);
	}

	RemoveDplicateFace(SealFace_DirectionLongRoundThroughHole_31);
	RemoveDplicateFace(UsedDirectionFaceVector);

	//第四步：筛选剩余完整轴向圆柱面，继续识别盲孔。
	std::vector<NXOpen::Face*> RemainingFullDirectionFaceVector_31;

	for (std::vector<Face*>::size_type i = 0; i != sealdirection_FaceVector.size(); i++)
	{
		Face *EachFace = sealdirection_FaceVector[i];

		if (Is_Face_in_lpFace(EachFace, UsedDirectionFaceVector) != -1)
		{
			continue;
		}

		if (Get_FullCircle_Num1(EachFace) >= 2)
		{
			RemainingFullDirectionFaceVector_31.push_back(EachFace);
		}
	}

	//第四步A：识别轴向倒圆角盲孔。
	for (std::vector<Face*>::size_type i = 0; i != RemainingFullDirectionFaceVector_31.size(); i++)
	{
		Face *EachFace = RemainingFullDirectionFaceVector_31[i];

		if (Is_Face_in_lpFace(EachFace, UsedDirectionFaceVector) != -1)
		{
			continue;
		}

		std::vector<Face*> EachAd_FaceVector;
		get_Adjacent_Faces(EachFace, EachAd_FaceVector);

		Face *PlanerFace = NULL;
		Face *BlendFace = NULL;

		for (std::vector<Face*>::size_type j = 0; j != EachAd_FaceVector.size(); j++)
		{
			Face *AdjFace = EachAd_FaceVector[j];

			if (AdjFace->SolidFaceType() == Face::FaceTypePlanar)
			{
				PlanerFace = AdjFace;
			}
			else
			{
				Face::FaceType adjType = AdjFace->SolidFaceType();
				if (adjType == Face::FaceTypeSurfaceOfRevolution)//回转面作为底部圆角面
				{
					BlendFace = AdjFace;
				}
			}
		}

		if (PlanerFace != NULL && BlendFace != NULL)
		{
			//确认圆角面的另一侧连接底面平面。
			std::vector<Face*> BlendAd_FaceVector;
			get_Adjacent_Faces(BlendFace, BlendAd_FaceVector);

			Face *BottomPlanerFace = NULL;
			for (std::vector<Face*>::size_type j = 0; j != BlendAd_FaceVector.size(); j++)
			{
				Face *AdjFace = BlendAd_FaceVector[j];
				if (AdjFace != EachFace && AdjFace->SolidFaceType() == Face::FaceTypePlanar)
				{
					BottomPlanerFace = AdjFace;
					break;
				}
			}

			if (BottomPlanerFace != NULL)
			{
				SealFace_DirectionRoundBottomBlindHole_31.push_back(EachFace);
				UsedDirectionFaceVector.push_back(EachFace);
			}
		}
	}

	RemoveDplicateFace(SealFace_DirectionRoundBottomBlindHole_31);

	//第四步B：剩余未使用的完整轴向圆柱面作为普通盲孔。
	for (std::vector<Face*>::size_type i = 0; i != RemainingFullDirectionFaceVector_31.size(); i++)
	{
		Face *EachFace = RemainingFullDirectionFaceVector_31[i];

		if (Is_Face_in_lpFace(EachFace, UsedDirectionFaceVector) != -1)
		{
			continue;
		}

		SealFace_DirectionBlindHole_31.push_back(EachFace);
		UsedDirectionFaceVector.push_back(EachFace);
	}

	RemoveDplicateFace(SealFace_DirectionBlindHole_31);
	RemoveDplicateFace(UsedDirectionFaceVector);
}

//---------------------------------31新模型壁面孔识别---------------------------------
static bool GetWallNormalThreadedPinHoleFaces_31(
	NXOpen::Face* SeedCylinderFace_31,
	NXOpen::Face*& TopFace_31,
	NXOpen::Face*& TopInWallFace_31,
	NXOpen::Face*& MiddlePlanerFace_31,
	NXOpen::Face*& BottomFace_31)
{
	TopFace_31 = NULL;
	TopInWallFace_31 = NULL;
	MiddlePlanerFace_31 = NULL;
	BottomFace_31 = NULL;
	if (SeedCylinderFace_31 == NULL ||
		SeedCylinderFace_31->SolidFaceType() != Face::FaceTypeCylindrical ||
		Get_FullCircle_Num1(SeedCylinderFace_31) < 2)
	{
		return false;
	}

	std::vector<Face*> SeedAdjacentFaceVector_31;
	get_Adjacent_Faces(SeedCylinderFace_31, SeedAdjacentFaceVector_31);
	std::vector<Face*> PlanerFaceVector_31;
	for (std::vector<Face*>::size_type i = 0;
		i != SeedAdjacentFaceVector_31.size(); i++)
	{
		if (SeedAdjacentFaceVector_31[i]->SolidFaceType() == Face::FaceTypePlanar)
		{
			PlanerFaceVector_31.push_back(SeedAdjacentFaceVector_31[i]);
		}
	}
	RemoveDplicateFace(PlanerFaceVector_31);
	if (PlanerFaceVector_31.size() != 2)
	{
		return false;
	}

	int SeedType_31 = 0, SeedNormDir_31 = 0;
	double SeedPoint_31[3], SeedDir_31[3], SeedBox_31[6];
	double SeedRadius_31 = 0.0, SeedRadData_31 = 0.0;
	UF_MODL_ask_face_data(SeedCylinderFace_31->Tag(), &SeedType_31,
		SeedPoint_31, SeedDir_31, SeedBox_31,
		&SeedRadius_31, &SeedRadData_31, &SeedNormDir_31);

	int ValidPathCount_31 = 0;
	for (int PlanerIndex_31 = 0; PlanerIndex_31 < 2; PlanerIndex_31++)
	{
		Face* CandidateMiddlePlanerFace_31 = PlanerFaceVector_31[PlanerIndex_31];
		std::vector<Face*> PlanerAdjacentFaceVector_31;
		get_Adjacent_Faces(CandidateMiddlePlanerFace_31, PlanerAdjacentFaceVector_31);
		std::vector<Face*> CandidateTopCylinderFaceVector_31;
		for (std::vector<Face*>::size_type i = 0;
			i != PlanerAdjacentFaceVector_31.size(); i++)
		{
			Face* CandidateFace_31 = PlanerAdjacentFaceVector_31[i];
			if (CandidateFace_31->Tag() != SeedCylinderFace_31->Tag() &&
				CandidateFace_31->SolidFaceType() == Face::FaceTypeCylindrical)
			{
				CandidateTopCylinderFaceVector_31.push_back(CandidateFace_31);
			}
		}
		RemoveDplicateFace(CandidateTopCylinderFaceVector_31);
		if (CandidateTopCylinderFaceVector_31.size() != 1)
		{
			continue;
		}

		Face* CandidateTopInWallFace_31 = CandidateTopCylinderFaceVector_31[0];
		int TopType_31 = 0, TopNormDir_31 = 0;
		double TopPoint_31[3], TopDir_31[3], TopBox_31[6];
		double TopRadius_31 = 0.0, TopRadData_31 = 0.0;
		UF_MODL_ask_face_data(CandidateTopInWallFace_31->Tag(), &TopType_31,
			TopPoint_31, TopDir_31, TopBox_31,
			&TopRadius_31, &TopRadData_31, &TopNormDir_31);
		std::vector<Edge*> TopEdgeVector_31 = CandidateTopInWallFace_31->GetEdges();
		if (TopNormDir_31 != -1 || TopRadius_31 >= 35.0 || TopEdgeVector_31.size() >= 20)
		{
			continue;
		}

		Vector3d SeedDirection_31(SeedDir_31[0], SeedDir_31[1], SeedDir_31[2]);
		Vector3d TopDirection_31(TopDir_31[0], TopDir_31[1], TopDir_31[2]);
		double AxisAngle_31 = get_Angle_Two_vector3d(SeedDirection_31, TopDirection_31);
		AxisAngle_31 = AxisAngle_31 / PI * 180;
		if (!(AxisAngle_31 < 1 || AxisAngle_31 > 179))
		{
			continue;
		}

		Vector3d Delta_31(TopPoint_31[0] - SeedPoint_31[0],
			TopPoint_31[1] - SeedPoint_31[1],
			TopPoint_31[2] - SeedPoint_31[2]);
		Vector3d Cross_31(Delta_31.Y * SeedDirection_31.Z - Delta_31.Z * SeedDirection_31.Y,
			Delta_31.Z * SeedDirection_31.X - Delta_31.X * SeedDirection_31.Z,
			Delta_31.X * SeedDirection_31.Y - Delta_31.Y * SeedDirection_31.X);
		double DirectionLength_31 = sqrt(SeedDirection_31.X * SeedDirection_31.X +
			SeedDirection_31.Y * SeedDirection_31.Y + SeedDirection_31.Z * SeedDirection_31.Z);
		double CrossLength_31 = sqrt(Cross_31.X * Cross_31.X +
			Cross_31.Y * Cross_31.Y + Cross_31.Z * Cross_31.Z);
		if (DirectionLength_31 <= 0.0 || CrossLength_31 / DirectionLength_31 >= 0.01 ||
			SeedRadius_31 >= TopRadius_31 || fabs(SeedRadius_31 - TopRadius_31) <= 0.01)
		{
			continue;
		}

		std::vector<Face*> TopAdjacentFaceVector_31;
		get_Adjacent_Faces(CandidateTopInWallFace_31, TopAdjacentFaceVector_31);
		std::vector<Face*> CandidateTopFaceVector_31;
		for (std::vector<Face*>::size_type i = 0; i != TopAdjacentFaceVector_31.size(); i++)
		{
			Face* CandidateFace_31 = TopAdjacentFaceVector_31[i];
			if (CandidateFace_31->Tag() != CandidateMiddlePlanerFace_31->Tag() &&
				CandidateFace_31->SolidFaceType() == Face::FaceTypePlanar)
			{
				CandidateTopFaceVector_31.push_back(CandidateFace_31);
			}
		}
		RemoveDplicateFace(CandidateTopFaceVector_31);
		if (CandidateTopFaceVector_31.size() != 1)
		{
			continue;
		}

		Face* CandidateTopFace_31 = CandidateTopFaceVector_31[0];
		Face* CandidateBottomFace_31 = PlanerFaceVector_31[1 - PlanerIndex_31];
		int TopPlanerType_31 = 0, TopPlanerNormDir_31 = 0;
		double TopPlanerPoint_31[3], TopPlanerDir_31[3], TopPlanerBox_31[6];
		double TopPlanerRadius_31 = 0.0, TopPlanerRadData_31 = 0.0;
		UF_MODL_ask_face_data(CandidateTopFace_31->Tag(), &TopPlanerType_31,
			TopPlanerPoint_31, TopPlanerDir_31, TopPlanerBox_31,
			&TopPlanerRadius_31, &TopPlanerRadData_31, &TopPlanerNormDir_31);

		int MiddlePlanerType_31 = 0, MiddlePlanerNormDir_31 = 0;
		double MiddlePlanerPoint_31[3], MiddlePlanerDir_31[3], MiddlePlanerBox_31[6];
		double MiddlePlanerRadius_31 = 0.0, MiddlePlanerRadData_31 = 0.0;
		UF_MODL_ask_face_data(CandidateMiddlePlanerFace_31->Tag(), &MiddlePlanerType_31,
			MiddlePlanerPoint_31, MiddlePlanerDir_31, MiddlePlanerBox_31,
			&MiddlePlanerRadius_31, &MiddlePlanerRadData_31, &MiddlePlanerNormDir_31);

		int BottomPlanerType_31 = 0, BottomPlanerNormDir_31 = 0;
		double BottomPlanerPoint_31[3], BottomPlanerDir_31[3], BottomPlanerBox_31[6];
		double BottomPlanerRadius_31 = 0.0, BottomPlanerRadData_31 = 0.0;
		UF_MODL_ask_face_data(CandidateBottomFace_31->Tag(), &BottomPlanerType_31,
			BottomPlanerPoint_31, BottomPlanerDir_31, BottomPlanerBox_31,
			&BottomPlanerRadius_31, &BottomPlanerRadData_31, &BottomPlanerNormDir_31);

		Vector3d TopPlanerNormal_31(TopPlanerDir_31[0], TopPlanerDir_31[1], TopPlanerDir_31[2]);
		Vector3d MiddlePlanerNormal_31(MiddlePlanerDir_31[0], MiddlePlanerDir_31[1], MiddlePlanerDir_31[2]);
		Vector3d BottomPlanerNormal_31(BottomPlanerDir_31[0], BottomPlanerDir_31[1], BottomPlanerDir_31[2]);
		double TopMiddleAngle_31 = get_Angle_Two_vector3d(TopPlanerNormal_31, MiddlePlanerNormal_31);
		double BottomMiddleAngle_31 = get_Angle_Two_vector3d(BottomPlanerNormal_31, MiddlePlanerNormal_31);
		TopMiddleAngle_31 = TopMiddleAngle_31 / PI * 180;
		BottomMiddleAngle_31 = BottomMiddleAngle_31 / PI * 180;
		if (TopMiddleAngle_31 >= 1 || BottomMiddleAngle_31 >= 1)
		{
			continue;
		}

		ValidPathCount_31++;
		TopFace_31 = CandidateTopFace_31;
		TopInWallFace_31 = CandidateTopInWallFace_31;
		MiddlePlanerFace_31 = CandidateMiddlePlanerFace_31;
		BottomFace_31 = CandidateBottomFace_31;
	}

	if (ValidPathCount_31 != 1)
	{
		TopFace_31 = NULL;
		TopInWallFace_31 = NULL;
		MiddlePlanerFace_31 = NULL;
		BottomFace_31 = NULL;
		return false;
	}
	return true;
}

void WallMillRecognition_31(
    std::vector<NXOpen::Face*>& NonDirectionCylinderFaceVector_31,
    std::vector<NXOpen::Face*>& LeftSealHole_FaceVector,
    std::vector<NXOpen::Face*>& SealFace_WallOneRightOneCircleThreadedPinHole_31,
    std::vector<NXOpen::Face*>& SealFace_WallNormalThreadedPinHole_31,
    std::vector<NXOpen::Face*>& SealFace_WallThreadedMountingBossHole_31
)
{
	std::vector<NXOpen::Face*> UsedWallThreadedPinHoleFaceVector_31;

	//第五步：识别壁面倒角螺纹销孔。
	for (std::vector<Face*>::size_type i = 0; i != NonDirectionCylinderFaceVector_31.size(); i++)
	{
		Face *EachFace = NonDirectionCylinderFaceVector_31[i];

		if (Is_Face_in_lpFace(EachFace, UsedWallThreadedPinHoleFaceVector_31) != -1)
		{
			continue;
		}

		if (Get_FullCircle_Num1(EachFace) < 2)
		{
			continue;
		}

		std::vector<Face*> EachAd_FaceVector;
		get_Adjacent_Faces(EachFace, EachAd_FaceVector);

		Face *BlendFace = NULL;
		Face *RightFace = NULL;

		for (std::vector<Face*>::size_type j = 0; j != EachAd_FaceVector.size(); j++)
		{
			Face *AdjFace = EachAd_FaceVector[j];
			Face::FaceType adjType = AdjFace->SolidFaceType();

			if (adjType == Face::FaceTypeSurfaceOfRevolution)//SurfaceOfRevolution
			{
				BlendFace = AdjFace;
			}
			else if (AdjFace->SolidFaceType() == Face::FaceTypeConical)
			{
				RightFace = AdjFace;
			}
		}

		if (BlendFace == NULL || RightFace == NULL)
		{
			continue;
		}

		std::vector<Face*> BlendAd_FaceVector;
		get_Adjacent_Faces(BlendFace, BlendAd_FaceVector);

		Face *BottomFace = NULL;
		for (std::vector<Face*>::size_type j = 0; j != BlendAd_FaceVector.size(); j++)
		{
			Face *AdjFace = BlendAd_FaceVector[j];
			if (AdjFace != EachFace && AdjFace->SolidFaceType() == Face::FaceTypePlanar)
			{
				BottomFace = AdjFace;
				break;
			}
		}

		if (BottomFace == NULL)
		{
			continue;
		}

		std::vector<Face*> RightAd_FaceVector;
		get_Adjacent_Faces(RightFace, RightAd_FaceVector);

		Face *MiddlePlanerFace = NULL;
		for (std::vector<Face*>::size_type j = 0; j != RightAd_FaceVector.size(); j++)
		{
			Face *AdjFace = RightAd_FaceVector[j];
			if (AdjFace != EachFace && AdjFace->SolidFaceType() == Face::FaceTypePlanar)
			{
				MiddlePlanerFace = AdjFace;
				break;
			}
		}

		if (MiddlePlanerFace == NULL)
		{
			continue;
		}

		std::vector<Face*> PlanerAd_FaceVector;
		get_Adjacent_Faces(MiddlePlanerFace, PlanerAd_FaceVector);

		Face *TopInWallFace = NULL;
		for (std::vector<Face*>::size_type j = 0; j != PlanerAd_FaceVector.size(); j++)
		{
			Face *CandidateFace = PlanerAd_FaceVector[j];
			if (CandidateFace != RightFace && CandidateFace->SolidFaceType() == Face::FaceTypeCylindrical)
			{
				TopInWallFace = CandidateFace;
				break;
			}
		}

		if (TopInWallFace == NULL)
		{
			continue;
		}

		{
			int type1 = 0, norm_dir1 = 0;
			double point1[3], dir1[3], box1[6], radius1, rad_data1;
			UF_MODL_ask_face_data(EachFace->Tag(), &type1, point1, dir1, box1, &radius1, &rad_data1, &norm_dir1);

			int type2 = 0, norm_dir2 = 0;
			double point2[3], dir2[3], box2[6], radius2, rad_data2;
			UF_MODL_ask_face_data(TopInWallFace->Tag(), &type2, point2, dir2, box2, &radius2, &rad_data2, &norm_dir2);

			std::vector<Edge*> TopEdges = TopInWallFace->GetEdges();
			if (norm_dir2 != -1 || radius2 >= 35 || TopEdges.size() >= 20)
			{
				continue;
			}

			Vector3d Dir1(dir1[0], dir1[1], dir1[2]);
			Vector3d Dir2(dir2[0], dir2[1], dir2[2]);

			double AxisAngle = get_Angle_Two_vector3d(Dir1, Dir2);
			AxisAngle = AxisAngle / PI * 180;

			if (AxisAngle < 1 || AxisAngle > 179)
			{
				Vector3d Delta(point2[0] - point1[0], point2[1] - point1[1], point2[2] - point1[2]);
				Vector3d Cross(Delta.Y * Dir1.Z - Delta.Z * Dir1.Y,
				               Delta.Z * Dir1.X - Delta.X * Dir1.Z,
				               Delta.X * Dir1.Y - Delta.Y * Dir1.X);
				double DirLength = sqrt(Dir1.X * Dir1.X + Dir1.Y * Dir1.Y + Dir1.Z * Dir1.Z);
				double CrossLength = sqrt(Cross.X * Cross.X + Cross.Y * Cross.Y + Cross.Z * Cross.Z);
				double AxisDistance = CrossLength / DirLength;

				if (AxisDistance < 0.01 && radius1 < radius2 && fabs(radius1 - radius2) > 0.01)
				{
					std::vector<Face*> TopAd_FaceVector;
					get_Adjacent_Faces(TopInWallFace, TopAd_FaceVector);

					Face *TopFace = NULL;
					for (std::vector<Face*>::size_type j = 0; j != TopAd_FaceVector.size(); j++)
					{
						Face *AdjFace = TopAd_FaceVector[j];
						if (AdjFace != MiddlePlanerFace && AdjFace->SolidFaceType() == Face::FaceTypePlanar)
						{
							TopFace = AdjFace;
							break;
						}
					}

					if (TopFace != NULL)
					{
						SealFace_WallOneRightOneCircleThreadedPinHole_31.push_back(EachFace);
						UsedWallThreadedPinHoleFaceVector_31.push_back(EachFace);
						UsedWallThreadedPinHoleFaceVector_31.push_back(TopInWallFace);
					}
				}
			}
		}
	}

	RemoveDplicateFace(SealFace_WallOneRightOneCircleThreadedPinHole_31);
	RemoveDplicateFace(UsedWallThreadedPinHoleFaceVector_31);

	//第六步：识别壁面普通螺纹销孔。
	for (std::vector<Face*>::size_type i = 0; i != NonDirectionCylinderFaceVector_31.size(); i++)
	{
		Face *EachFace = NonDirectionCylinderFaceVector_31[i];

		if (Is_Face_in_lpFace(EachFace, UsedWallThreadedPinHoleFaceVector_31) != -1)
		{
			continue;
		}

		Face* TopFace_31 = NULL;
		Face* TopInWallFace_31 = NULL;
		Face* MiddlePlanerFace_31 = NULL;
		Face* BottomFace_31 = NULL;
		if (!GetWallNormalThreadedPinHoleFaces_31(EachFace,
			TopFace_31, TopInWallFace_31, MiddlePlanerFace_31, BottomFace_31))
		{
			continue;
		}

		SealFace_WallNormalThreadedPinHole_31.push_back(EachFace);
		UsedWallThreadedPinHoleFaceVector_31.push_back(EachFace);
		UsedWallThreadedPinHoleFaceVector_31.push_back(TopInWallFace_31);
	}

	RemoveDplicateFace(SealFace_WallNormalThreadedPinHole_31);
	RemoveDplicateFace(UsedWallThreadedPinHoleFaceVector_31);

		//第七步：识别壁面螺纹安装柱孔。
		for (std::vector<Face*>::size_type i = 0; i != NonDirectionCylinderFaceVector_31.size(); i++)
		{
			Face *EachFace = NonDirectionCylinderFaceVector_31[i];

			if (Is_Face_in_lpFace(EachFace, UsedWallThreadedPinHoleFaceVector_31) != -1)
			{
				continue;
			}

			Face* InWallFace = EachFace;

			if (Get_FullCircle_Num1(InWallFace) < 2)
			{
				continue;
			}

			int typeIW = 0, norm_dirIW = 0;
			double pointIW[3], dirIW[3], boxIW[6], radiusIW, rad_dataIW;
			UF_MODL_ask_face_data(InWallFace->Tag(), &typeIW, pointIW, dirIW, boxIW, &radiusIW, &rad_dataIW, &norm_dirIW);
			std::vector<Edge*> IWEdges = InWallFace->GetEdges();

			if (norm_dirIW != -1 || radiusIW >= 35 || IWEdges.size() >= 20)
			{
				continue;
			}

			std::vector<Face*> InWallAdFaceVector;
			get_Adjacent_Faces(InWallFace, InWallAdFaceVector);

			std::vector<NXOpen::Face*> PlanerFaceVector_31;

			for (std::vector<Face*>::size_type j = 0; j != InWallAdFaceVector.size(); j++)
			{
				Face *AdjFace = InWallAdFaceVector[j];
				if (AdjFace->SolidFaceType() == Face::FaceTypePlanar)
				{
					PlanerFaceVector_31.push_back(AdjFace);
				}
			}

			RemoveDplicateFace(PlanerFaceVector_31);

			if (PlanerFaceVector_31.size() != 2)
			{
				continue;
			}

			Face* TopFace = NULL;
			Face* BottomFace = NULL;
			Face* OuterCylinderFace = NULL;
			Face* CircleFace = NULL;
			int TopFaceCandidateNum_31 = 0;

			for (int p = 0; p < 2; p++)
			{
				Face* CandidatePlanerFace = PlanerFaceVector_31[p];

				std::vector<Face*> PlanerAdFaceVector;
				get_Adjacent_Faces(CandidatePlanerFace, PlanerAdFaceVector);

				int OuterCylinderNum_31 = 0;
				Face* CandidateOuterCylinderFace = NULL;

				for (std::vector<Face*>::size_type j = 0; j != PlanerAdFaceVector.size(); j++)
				{
					Face *CandidateFace = PlanerAdFaceVector[j];

					if (CandidateFace == InWallFace)
					{
						continue;
					}

					if (CandidateFace->SolidFaceType() != Face::FaceTypeCylindrical)
					{
						continue;
					}

					int typeOC = 0, norm_dirOC = 0;
					double pointOC[3], dirOC[3], boxOC[6], radiusOC, rad_dataOC;
					UF_MODL_ask_face_data(CandidateFace->Tag(), &typeOC, pointOC, dirOC, boxOC, &radiusOC, &rad_dataOC, &norm_dirOC);

					if (norm_dirOC == 1)
					{
						OuterCylinderNum_31++;
						CandidateOuterCylinderFace = CandidateFace;
					}
				}

				if (OuterCylinderNum_31 != 1)
				{
					continue;
				}

				int typeOC2 = 0, norm_dirOC2 = 0;
				double pointOC2[3], dirOC2[3], boxOC2[6], radiusOC2, rad_dataOC2;
				UF_MODL_ask_face_data(CandidateOuterCylinderFace->Tag(), &typeOC2, pointOC2, dirOC2, boxOC2, &radiusOC2, &rad_dataOC2, &norm_dirOC2);

				Vector3d InnerDirVector(dirIW[0], dirIW[1], dirIW[2]);
				Vector3d OuterDirVector(dirOC2[0], dirOC2[1], dirOC2[2]);

				double AxisAngle = get_Angle_Two_vector3d(InnerDirVector, OuterDirVector);
				AxisAngle = AxisAngle / PI * 180;

				if (!(AxisAngle < 1 || AxisAngle > 179))
				{
					continue;
				}

				Vector3d Delta(pointOC2[0] - pointIW[0], pointOC2[1] - pointIW[1], pointOC2[2] - pointIW[2]);
				Vector3d Cross(Delta.Y * InnerDirVector.Z - Delta.Z * InnerDirVector.Y,
				               Delta.Z * InnerDirVector.X - Delta.X * InnerDirVector.Z,
				               Delta.X * InnerDirVector.Y - Delta.Y * InnerDirVector.X);
				double DirLength = sqrt(InnerDirVector.X * InnerDirVector.X + InnerDirVector.Y * InnerDirVector.Y + InnerDirVector.Z * InnerDirVector.Z);
				double CrossLength = sqrt(Cross.X * Cross.X + Cross.Y * Cross.Y + Cross.Z * Cross.Z);
				double AxisDistance = CrossLength / DirLength;

				if (!(AxisDistance < 0.01))
				{
					continue;
				}

				if (!(radiusOC2 > radiusIW && fabs(radiusOC2 - radiusIW) > 0.01))
				{
					continue;
				}

				std::vector<Face*> OuterCylinderAdFaceVector;
				get_Adjacent_Faces(CandidateOuterCylinderFace, OuterCylinderAdFaceVector);

				bool HasCircle_31 = false;
				Face* CandidateCircleFace = NULL;

				for (std::vector<Face*>::size_type j = 0; j != OuterCylinderAdFaceVector.size(); j++)
				{
					Face *AdjFace = OuterCylinderAdFaceVector[j];
					if (AdjFace != CandidatePlanerFace)
					{
						Face::FaceType adjType = AdjFace->SolidFaceType();
						if (adjType == Face::FaceTypeBlending)
						{
							HasCircle_31 = true;
							CandidateCircleFace = AdjFace;
							break;
						}
					}
				}

				if (!HasCircle_31)
				{
					continue;
				}

				TopFaceCandidateNum_31++;
				TopFace = CandidatePlanerFace;
				OuterCylinderFace = CandidateOuterCylinderFace;
				CircleFace = CandidateCircleFace;
			}

			if (TopFaceCandidateNum_31 != 1)
			{
				continue;
			}

			if (PlanerFaceVector_31[0] == TopFace)
			{
				BottomFace = PlanerFaceVector_31[1];
			}
			else
			{
				BottomFace = PlanerFaceVector_31[0];
			}

			if (TopFace == NULL || BottomFace == NULL || TopFace == BottomFace
				|| OuterCylinderFace == NULL || CircleFace == NULL)
			{
				continue;
			}

			SealFace_WallThreadedMountingBossHole_31.push_back(InWallFace);
			UsedWallThreadedPinHoleFaceVector_31.push_back(InWallFace);
		}

		RemoveDplicateFace(SealFace_WallThreadedMountingBossHole_31);
		RemoveDplicateFace(UsedWallThreadedPinHoleFaceVector_31);

	//========== Remaining faces -> LeftSealHole_FaceVector ==========
	for (std::vector<Face*>::size_type i = 0; i != NonDirectionCylinderFaceVector_31.size(); i++)
	{
		Face *EachFace = NonDirectionCylinderFaceVector_31[i];

		if (Is_Face_in_lpFace(EachFace, UsedWallThreadedPinHoleFaceVector_31) != -1)
		{
			continue;
		}

		LeftSealHole_FaceVector.push_back(EachFace);
	}

	RemoveDplicateFace(LeftSealHole_FaceVector);
}

//---------------------------------31新模型轴向孔创建---------------------------------

void CreateDirectionMillFeature_31(
    NXOpen::Vector3d _Approach_Normal,
    const std::vector<NXOpen::Face*>& SealFace_DirectionStepThroughHole_31,
    const std::vector<NXOpen::Face*>& SealFace_DirectionLongRoundThroughHole_31,
    const std::vector<NXOpen::Face*>& SealFace_DirectionRoundBottomBlindHole_31,
    const std::vector<NXOpen::Face*>& SealFace_DirectionBlindHole_31,
    std::vector<DirectionStepThroughHole_31*>& Feature_DirectionStepThroughHole_31,
    std::vector<DirectionLongRoundThroughHole_31*>& Feature_DirectionLongRoundThroughHole_31,
    std::vector<DirectionRoundBottomBlindHole_31*>& Feature_DirectionRoundBottomBlindHole_31,
    std::vector<DirectionBlindHole_31*>& Feature_DirectionBlindHole_31
)
{
	//一、创建轴向阶梯通孔。
	for (std::vector<Face*>::size_type i = 0; i != SealFace_DirectionStepThroughHole_31.size(); i++)
	{
		Face *EachFace = SealFace_DirectionStepThroughHole_31[i];

		std::vector<Face*> EachAd_FaceVector;
		get_Adjacent_Faces(EachFace, EachAd_FaceVector);

		bool IsCreated = false;

		for (std::vector<Face*>::size_type j = 0; j != EachAd_FaceVector.size(); j++)
		{
			Face *EachPlanerFace = EachAd_FaceVector[j];

			if (EachPlanerFace->SolidFaceType() != Face::FaceTypePlanar)
			{
				continue;
			}

			//从相邻平面继续寻找第二层圆柱面。
			std::vector<Face*> PlanerAd_FaceVector;
			get_Adjacent_Faces(EachPlanerFace, PlanerAd_FaceVector);

			for (std::vector<Face*>::size_type k = 0; k != PlanerAd_FaceVector.size(); k++)
			{
				Face *OtherCylinderFace = PlanerAd_FaceVector[k];

				if (OtherCylinderFace == EachFace)
				{
					continue;
				}

				if (OtherCylinderFace->SolidFaceType() != Face::FaceTypeCylindrical)
				{
					continue;
				}

				int type2 = 0, norm_dir2 = 0;
				double point2[3], dir2[3], box2[6], radius2, rad_data2;
				UF_MODL_ask_face_data(OtherCylinderFace->Tag(), &type2, point2, dir2, box2, &radius2, &rad_data2, &norm_dir2);
				std::vector<Edge*> OtherEdges = OtherCylinderFace->GetEdges();

				if (norm_dir2 != -1 || radius2 >= 35 || OtherEdges.size() >= 20)
				{
					continue;
				}

				if (Get_FullCircle_Num1(OtherCylinderFace) < 2)
				{
					continue;
				}

				//判断两个圆柱面是否同轴。
				int type1 = 0, norm_dir1 = 0;
				double point1[3], dir1[3], box1[6], radius1, rad_data1;
				UF_MODL_ask_face_data(EachFace->Tag(), &type1, point1, dir1, box1, &radius1, &rad_data1, &norm_dir1);

				Vector3d Dir1(dir1[0], dir1[1], dir1[2]);
				Vector3d Dir2(dir2[0], dir2[1], dir2[2]);

				double AxisAngle = get_Angle_Two_vector3d(Dir1, Dir2);
				AxisAngle = AxisAngle / PI * 180;

				if (AxisAngle < 1 || AxisAngle > 179)
				{
					Vector3d Delta(point2[0] - point1[0], point2[1] - point1[1], point2[2] - point1[2]);
					Vector3d Cross(Delta.Y * Dir1.Z - Delta.Z * Dir1.Y,
					               Delta.Z * Dir1.X - Delta.X * Dir1.Z,
					               Delta.X * Dir1.Y - Delta.Y * Dir1.X);
					double DirLength = sqrt(Dir1.X * Dir1.X + Dir1.Y * Dir1.Y + Dir1.Z * Dir1.Z);
					double CrossLength = sqrt(Cross.X * Cross.X + Cross.Y * Cross.Y + Cross.Z * Cross.Z);
					double AxisDistance = CrossLength / DirLength;

					if (AxisDistance < 0.01 && fabs(radius1 - radius2) > 0.01)
					{
						//查找两个圆柱面的端面。
						std::vector<Face*> EachFaceAd_FaceVector;
						get_Adjacent_Faces(EachFace, EachFaceAd_FaceVector);
						std::vector<Face*> OtherAd_FaceVector;
						get_Adjacent_Faces(OtherCylinderFace, OtherAd_FaceVector);

						Face *EndFace1 = NULL;
						Face *EndFace2 = NULL;

						for (std::vector<Face*>::size_type m = 0; m != EachFaceAd_FaceVector.size(); m++)
						{
							Face *AdjFace = EachFaceAd_FaceVector[m];
							if (AdjFace != EachPlanerFace && AdjFace->SolidFaceType() == Face::FaceTypePlanar)
							{
								EndFace1 = AdjFace;
								break;
							}
						}

						for (std::vector<Face*>::size_type m = 0; m != OtherAd_FaceVector.size(); m++)
						{
							Face *AdjFace = OtherAd_FaceVector[m];
							if (AdjFace != EachPlanerFace && AdjFace->SolidFaceType() == Face::FaceTypePlanar)
							{
								EndFace2 = AdjFace;
								break;
							}
						}

						if (EndFace1 != NULL && EndFace2 != NULL && EndFace1 != EndFace2
							&& EndFace1 != EachPlanerFace && EndFace2 != EachPlanerFace)
						{
							//根据投影方向确定顶面和底面。
							int t1 = 0, nd1 = 0;
							double pt1[3], d1[3], bx1[6], r1, rd1;
							UF_MODL_ask_face_data(EndFace1->Tag(), &t1, pt1, d1, bx1, &r1, &rd1, &nd1);

							int t2 = 0, nd2 = 0;
							double pt2[3], d2[3], bx2[6], r2, rd2;
							UF_MODL_ask_face_data(EndFace2->Tag(), &t2, pt2, d2, bx2, &r2, &rd2, &nd2);

							double Proj1 = pt1[0] * _Approach_Normal.X + pt1[1] * _Approach_Normal.Y + pt1[2] * _Approach_Normal.Z;
							double Proj2 = pt2[0] * _Approach_Normal.X + pt2[1] * _Approach_Normal.Y + pt2[2] * _Approach_Normal.Z;

							Face *TopFace = NULL;
							Face *BottomFace = NULL;
							Face *TopInWallFace = NULL;
							Face *BottomInWallFace = NULL;

							if (Proj1 >= Proj2)
							{
								TopFace = EndFace1;
								BottomFace = EndFace2;
							}
							else
							{
								TopFace = EndFace2;
								BottomFace = EndFace1;
							}

							//根据相邻关系确定顶面对应的圆柱面。
							std::vector<Face*> TopAd_FaceVector;
							get_Adjacent_Faces(TopFace, TopAd_FaceVector);
							if (Is_Face_in_lpFace(EachFace, TopAd_FaceVector) != -1)
							{
								TopInWallFace = EachFace;
								BottomInWallFace = OtherCylinderFace;
							}
							else
							{
								TopInWallFace = OtherCylinderFace;
								BottomInWallFace = EachFace;
							}

							DirectionStepThroughHole_31* Feature = new DirectionStepThroughHole_31;
							Feature->TopFaceVector.push_back(TopFace);
							Feature->TopInWallVector.push_back(TopInWallFace);
							Feature->PlanerVector.push_back(EachPlanerFace);
							Feature->BottomInWallVector.push_back(BottomInWallFace);
							Feature->BottomFaceVector.push_back(BottomFace);
							Feature->name = NULL;

							Feature_DirectionStepThroughHole_31.push_back(Feature);
							IsCreated = true;
							break;
						}
					}
				}
			}

			if (IsCreated)
			{
				break;
			}
		}
	}

	//二、创建轴向长圆通孔。
	for (std::vector<Face*>::size_type i = 0; i != SealFace_DirectionLongRoundThroughHole_31.size(); i++)
	{
		Face *EachFace = SealFace_DirectionLongRoundThroughHole_31[i];

		std::vector<Face*> EachAd_FaceVector;
		get_Adjacent_Faces(EachFace, EachAd_FaceVector);

		//查找与种子面通过直线公共边连接的平面。
		std::vector<NXOpen::Face*> PlanerFaceVector;

		for (std::vector<Face*>::size_type j = 0; j != EachAd_FaceVector.size(); j++)
		{
			Face *AdjFace = EachAd_FaceVector[j];

			if (AdjFace->SolidFaceType() != Face::FaceTypePlanar)
			{
				continue;
			}

			std::vector<Edge*> Corporate_EdgeVector;
			GetEdge_From_TwoFaces(EachFace, AdjFace, Corporate_EdgeVector);

			bool HasLinearEdge = false;
			for (std::vector<Edge*>::size_type k = 0; k != Corporate_EdgeVector.size(); k++)
			{
				int edge_type;
				UF_MODL_ask_edge_type(Corporate_EdgeVector[k]->Tag(), &edge_type);
				if (edge_type == UF_MODL_LINEAR_EDGE)
				{
					HasLinearEdge = true;
					break;
				}
			}

			if (HasLinearEdge)
			{
				PlanerFaceVector.push_back(AdjFace);
			}
		}

		RemoveDplicateFace(PlanerFaceVector);

		if (PlanerFaceVector.size() != 2)
		{
			continue;
		}

		Face *PlanerFace1 = PlanerFaceVector[0];
		Face *PlanerFace2 = PlanerFaceVector[1];

		//寻找同时与两个平面相邻的第二个圆柱面。
		std::vector<Face*> Planer1Ad_FaceVector;
		std::vector<Face*> Planer2Ad_FaceVector;
		get_Adjacent_Faces(PlanerFace1, Planer1Ad_FaceVector);
		get_Adjacent_Faces(PlanerFace2, Planer2Ad_FaceVector);

		std::vector<NXOpen::Face*> OtherCylinderFaceVector;

		for (std::vector<Face*>::size_type j = 0; j != Planer1Ad_FaceVector.size(); j++)
		{
			Face *CandidateFace = Planer1Ad_FaceVector[j];

			if (Is_Face_in_lpFace(CandidateFace, Planer2Ad_FaceVector) == -1)
			{
				continue;
			}

			if (CandidateFace == EachFace)
			{
				continue;
			}

			if (CandidateFace->SolidFaceType() != Face::FaceTypeCylindrical)
			{
				continue;
			}

			int tc = 0, nc = 0;
			double pc[3], dc[3], bc[6], rc, rdc;
			UF_MODL_ask_face_data(CandidateFace->Tag(), &tc, pc, dc, bc, &rc, &rdc, &nc);
			std::vector<Edge*> CandidateEdges = CandidateFace->GetEdges();

			if (nc != -1 || rc >= 35 || CandidateEdges.size() >= 20)
			{
				continue;
			}

			if (Get_FullCircle_Num1(CandidateFace) != 0)
			{
				continue;
			}

			Vector3d CandDir(dc[0], dc[1], dc[2]);
			double CandAngle = get_Angle_Two_vector3d(_Approach_Normal, CandDir);
			CandAngle = CandAngle / PI * 180;
			if (!(CandAngle < 1 || CandAngle > 179))
			{
				continue;
			}

			//第二个圆柱面也必须通过直线公共边连接两个平面。
			std::vector<Edge*> CorEdges1;
			std::vector<Edge*> CorEdges2;
			GetEdge_From_TwoFaces(CandidateFace, PlanerFace1, CorEdges1);
			GetEdge_From_TwoFaces(CandidateFace, PlanerFace2, CorEdges2);

			bool HasLinear1 = false;
			for (std::vector<Edge*>::size_type k = 0; k != CorEdges1.size(); k++)
			{
				int edge_type;
				UF_MODL_ask_edge_type(CorEdges1[k]->Tag(), &edge_type);
				if (edge_type == UF_MODL_LINEAR_EDGE)
				{
					HasLinear1 = true;
					break;
				}
			}

			bool HasLinear2 = false;
			for (std::vector<Edge*>::size_type k = 0; k != CorEdges2.size(); k++)
			{
				int edge_type;
				UF_MODL_ask_edge_type(CorEdges2[k]->Tag(), &edge_type);
				if (edge_type == UF_MODL_LINEAR_EDGE)
				{
					HasLinear2 = true;
					break;
				}
			}

			if (HasLinear1 && HasLinear2)
			{
				OtherCylinderFaceVector.push_back(CandidateFace);
			}
		}

		RemoveDplicateFace(OtherCylinderFaceVector);

		if (OtherCylinderFaceVector.size() != 1)
		{
			continue;
		}

		Face *OtherCylinderFace = OtherCylinderFaceVector[0];

		//查找两个端面。
		std::vector<Face*> EachFaceAd2;
		std::vector<Face*> OtherAd2;
		get_Adjacent_Faces(EachFace, EachFaceAd2);
		get_Adjacent_Faces(OtherCylinderFace, OtherAd2);

		std::vector<NXOpen::Face*> EndFaceVector;

		for (std::vector<Face*>::size_type j = 0; j != EachFaceAd2.size(); j++)
		{
			Face *AdjFace = EachFaceAd2[j];
			if (AdjFace->SolidFaceType() == Face::FaceTypePlanar
				&& AdjFace != PlanerFace1 && AdjFace != PlanerFace2
				&& Is_Face_in_lpFace(AdjFace, OtherAd2) != -1)
			{
				EndFaceVector.push_back(AdjFace);
			}
		}

		RemoveDplicateFace(EndFaceVector);

		if (EndFaceVector.size() != 2)
		{
			continue;
		}

		//根据投影方向确定顶面和底面。
		int te1 = 0, ne1 = 0;
		double pe1[3], de1[3], be1[6], re1, rde1;
		UF_MODL_ask_face_data(EndFaceVector[0]->Tag(), &te1, pe1, de1, be1, &re1, &rde1, &ne1);

		int te2 = 0, ne2 = 0;
		double pe2[3], de2[3], be2[6], re2, rde2;
		UF_MODL_ask_face_data(EndFaceVector[1]->Tag(), &te2, pe2, de2, be2, &re2, &rde2, &ne2);

		double ProjE1 = pe1[0] * _Approach_Normal.X + pe1[1] * _Approach_Normal.Y + pe1[2] * _Approach_Normal.Z;
		double ProjE2 = pe2[0] * _Approach_Normal.X + pe2[1] * _Approach_Normal.Y + pe2[2] * _Approach_Normal.Z;

		Face *TopFace = NULL;
		Face *BottomFace = NULL;

		if (ProjE1 >= ProjE2)
		{
			TopFace = EndFaceVector[0];
			BottomFace = EndFaceVector[1];
		}
		else
		{
			TopFace = EndFaceVector[1];
			BottomFace = EndFaceVector[0];
		}

		DirectionLongRoundThroughHole_31* Feature = new DirectionLongRoundThroughHole_31;
		Feature->TopFaceVector.push_back(TopFace);
		Feature->CylinderVector.push_back(EachFace);
		Feature->CylinderVector.push_back(OtherCylinderFace);
		Feature->PlanerVector.push_back(PlanerFace1);
		Feature->PlanerVector.push_back(PlanerFace2);
		Feature->BottomFaceVector.push_back(BottomFace);
		Feature->name = NULL;

		Feature_DirectionLongRoundThroughHole_31.push_back(Feature);
	}

	//三、创建轴向倒圆角盲孔。
	for (std::vector<Face*>::size_type i = 0; i != SealFace_DirectionRoundBottomBlindHole_31.size(); i++)
	{
		Face *EachFace = SealFace_DirectionRoundBottomBlindHole_31[i];

		std::vector<Face*> EachAd_FaceVector;
		get_Adjacent_Faces(EachFace, EachAd_FaceVector);

		Face *TopFace = NULL;
		Face *CircleFace = NULL;

		for (std::vector<Face*>::size_type j = 0; j != EachAd_FaceVector.size(); j++)
		{
			Face *AdjFace = EachAd_FaceVector[j];

			if (AdjFace->SolidFaceType() == Face::FaceTypePlanar)
			{
				TopFace = AdjFace;
			}
			else
			{
				Face::FaceType adjType = AdjFace->SolidFaceType();
				if (adjType == Face::FaceTypeSurfaceOfRevolution)//回转面作为底部圆角面
				{
					CircleFace = AdjFace;
				}
			}
		}

		if (TopFace == NULL || CircleFace == NULL)
		{
			continue;
		}

		//查找与圆角面另一侧相邻的底面。
		std::vector<Face*> CircleAd_FaceVector;
		get_Adjacent_Faces(CircleFace, CircleAd_FaceVector);

		Face *BottomFace = NULL;
		for (std::vector<Face*>::size_type j = 0; j != CircleAd_FaceVector.size(); j++)
		{
			Face *AdjFace = CircleAd_FaceVector[j];
			if (AdjFace != EachFace && AdjFace->SolidFaceType() == Face::FaceTypePlanar)
			{
				BottomFace = AdjFace;
				break;
			}
		}

		if (BottomFace == NULL)
		{
			continue;
		}

		DirectionRoundBottomBlindHole_31* Feature = new DirectionRoundBottomBlindHole_31;
		Feature->TopFaceVector.push_back(TopFace);
		Feature->InWallVector.push_back(EachFace);
		Feature->CircleVector.push_back(CircleFace);
		Feature->BottomFaceVector.push_back(BottomFace);
		Feature->name = NULL;

		Feature_DirectionRoundBottomBlindHole_31.push_back(Feature);
	}

	//四、创建轴向普通盲孔。
	for (std::vector<Face*>::size_type i = 0; i != SealFace_DirectionBlindHole_31.size(); i++)
	{
		Face *EachFace = SealFace_DirectionBlindHole_31[i];

		std::vector<Face*> EachAd_FaceVector;
		get_Adjacent_Faces(EachFace, EachAd_FaceVector);

		std::vector<NXOpen::Face*> PlanerFaceVector;

		for (std::vector<Face*>::size_type j = 0; j != EachAd_FaceVector.size(); j++)
		{
			Face *AdjFace = EachAd_FaceVector[j];

			if (AdjFace->SolidFaceType() == Face::FaceTypePlanar)
			{
				PlanerFaceVector.push_back(AdjFace);
			}
		}

		RemoveDplicateFace(PlanerFaceVector);

		if (PlanerFaceVector.size() != 2)
		{
			continue;
		}

		//根据投影方向确定顶面和底面。
		int tp1 = 0, np1 = 0;
		double pp1[3], dp1[3], bp1[6], rp1, rdp1;
		UF_MODL_ask_face_data(PlanerFaceVector[0]->Tag(), &tp1, pp1, dp1, bp1, &rp1, &rdp1, &np1);

		int tp2 = 0, np2 = 0;
		double pp2[3], dp2[3], bp2[6], rp2, rdp2;
		UF_MODL_ask_face_data(PlanerFaceVector[1]->Tag(), &tp2, pp2, dp2, bp2, &rp2, &rdp2, &np2);

		double Proj1 = pp1[0] * _Approach_Normal.X + pp1[1] * _Approach_Normal.Y + pp1[2] * _Approach_Normal.Z;
		double Proj2 = pp2[0] * _Approach_Normal.X + pp2[1] * _Approach_Normal.Y + pp2[2] * _Approach_Normal.Z;

		Face *TopFace = NULL;
		Face *BottomFace = NULL;

		if (Proj1 >= Proj2)
		{
			TopFace = PlanerFaceVector[0];
			BottomFace = PlanerFaceVector[1];
		}
		else
		{
			TopFace = PlanerFaceVector[1];
			BottomFace = PlanerFaceVector[0];
		}

		DirectionBlindHole_31* Feature = new DirectionBlindHole_31;
		Feature->TopFaceVector.push_back(TopFace);
		Feature->InWallVector.push_back(EachFace);
		Feature->BottomFaceVector.push_back(BottomFace);
		Feature->name = NULL;

		Feature_DirectionBlindHole_31.push_back(Feature);
	}
}
//---------------------------------31新模型壁面孔创建---------------------------------
void CreateWallMillFeature_31(
    const std::vector<NXOpen::Face*>& SealFace_WallOneRightOneCircleThreadedPinHole_31,
    const std::vector<NXOpen::Face*>& SealFace_WallNormalThreadedPinHole_31,
    const std::vector<NXOpen::Face*>& SealFace_WallThreadedMountingBossHole_31,
    std::vector<WallOneRightOneCircleThreadedPinHole_31*>& Feature_WallOneRightOneCircleThreadedPinHole_31,
    std::vector<WallNormalThreadedPinHole_31*>& Feature_WallNormalThreadedPinHole_31,
    std::vector<WallThreadedMountingBossHole_31*>& Feature_WallThreadedMountingBossHole_31
)
{
	//创建壁面倒角螺纹销孔。
	for (std::vector<Face*>::size_type i = 0;
		i != SealFace_WallOneRightOneCircleThreadedPinHole_31.size(); i++)
	{
		Face *EachFace = SealFace_WallOneRightOneCircleThreadedPinHole_31[i];

		std::vector<Face*> EachAd_FaceVector;
		get_Adjacent_Faces(EachFace, EachAd_FaceVector);

		Face *BlendFace = NULL;
		Face *RightFace = NULL;
		Face *TopInWallFace = NULL;
		Face *TopFace = NULL;
		Face *MiddlePlanerFace = NULL;
		Face *BottomFace = NULL;

		for (std::vector<Face*>::size_type j = 0; j != EachAd_FaceVector.size(); j++)
		{
			Face *AdjFace = EachAd_FaceVector[j];
			Face::FaceType adjType = AdjFace->SolidFaceType();

			if (adjType == Face::FaceTypeSurfaceOfRevolution)//回转面作为圆角过渡面
			{
				BlendFace = AdjFace;
			}
			else if (AdjFace->SolidFaceType() == Face::FaceTypeConical)
			{
				RightFace = AdjFace;
			}
		}

		if (BlendFace == NULL || RightFace == NULL)
		{
			continue;
		}

		std::vector<Face*> BlendAd_FaceVector;
		get_Adjacent_Faces(BlendFace, BlendAd_FaceVector);
		for (std::vector<Face*>::size_type j = 0; j != BlendAd_FaceVector.size(); j++)
		{
			Face *AdjFace = BlendAd_FaceVector[j];
			if (AdjFace != EachFace && AdjFace->SolidFaceType() == Face::FaceTypePlanar)
			{
				BottomFace = AdjFace;
				break;
			}
		}

		std::vector<Face*> RightAd_FaceVector;
		get_Adjacent_Faces(RightFace, RightAd_FaceVector);
		for (std::vector<Face*>::size_type j = 0; j != RightAd_FaceVector.size(); j++)
		{
			Face *AdjFace = RightAd_FaceVector[j];
			if (AdjFace != EachFace && AdjFace->SolidFaceType() == Face::FaceTypePlanar)
			{
				MiddlePlanerFace = AdjFace;
				break;
			}
		}

		if (MiddlePlanerFace == NULL || BottomFace == NULL)
		{
			continue;
		}

		std::vector<Face*> PlanerAd_FaceVector;
		get_Adjacent_Faces(MiddlePlanerFace, PlanerAd_FaceVector);
		for (std::vector<Face*>::size_type j = 0; j != PlanerAd_FaceVector.size(); j++)
		{
			Face *CandidateFace = PlanerAd_FaceVector[j];
			if (CandidateFace != RightFace && CandidateFace->SolidFaceType() == Face::FaceTypeCylindrical)
			{
				TopInWallFace = CandidateFace;
				break;
			}
		}

		if (TopInWallFace == NULL)
		{
			continue;
		}

		std::vector<Face*> TopAd_FaceVector;
		get_Adjacent_Faces(TopInWallFace, TopAd_FaceVector);
		for (std::vector<Face*>::size_type j = 0; j != TopAd_FaceVector.size(); j++)
		{
			Face *AdjFace = TopAd_FaceVector[j];
			if (AdjFace != MiddlePlanerFace && AdjFace->SolidFaceType() == Face::FaceTypePlanar)
			{
				TopFace = AdjFace;
				break;
			}
		}

		if (TopFace == NULL)
		{
			continue;
		}

		WallOneRightOneCircleThreadedPinHole_31* Feature = new WallOneRightOneCircleThreadedPinHole_31;
		Feature->TopFaceVector.push_back(TopFace);
		Feature->TopInWallVector.push_back(TopInWallFace);
		Feature->PlanerVector.push_back(MiddlePlanerFace);
		Feature->RightVector.push_back(RightFace);
		Feature->BottomInWallVector.push_back(EachFace);
		Feature->CircleVector.push_back(BlendFace);
		Feature->BottomFaceVector.push_back(BottomFace);
		Feature->name = NULL;

		Feature_WallOneRightOneCircleThreadedPinHole_31.push_back(Feature);
	}

	//创建壁面普通螺纹销孔。
	for (std::vector<Face*>::size_type i = 0;
		i != SealFace_WallNormalThreadedPinHole_31.size(); i++)
	{
		Face *EachFace = SealFace_WallNormalThreadedPinHole_31[i];
		Face* TopFace_31 = NULL;
		Face* TopInWallFace_31 = NULL;
		Face* MiddlePlanerFace_31 = NULL;
		Face* BottomFace_31 = NULL;
		if (!GetWallNormalThreadedPinHoleFaces_31(EachFace,
			TopFace_31, TopInWallFace_31, MiddlePlanerFace_31, BottomFace_31))
		{
			continue;
		}

		WallNormalThreadedPinHole_31* Feature = new WallNormalThreadedPinHole_31;
		Feature->TopFaceVector.push_back(TopFace_31);
		Feature->TopInWallVector.push_back(TopInWallFace_31);
		Feature->PlanerVector.push_back(MiddlePlanerFace_31);
		Feature->BottomInWallVector.push_back(EachFace);
		Feature->BottomFaceVector.push_back(BottomFace_31);
		Feature->name = NULL;

		Feature_WallNormalThreadedPinHole_31.push_back(Feature);
	}

		//创建壁面螺纹安装柱孔。
		for (std::vector<Face*>::size_type i = 0;
			i != SealFace_WallThreadedMountingBossHole_31.size(); i++)
		{
			Face* InWallFace = SealFace_WallThreadedMountingBossHole_31[i];

			if (Get_FullCircle_Num1(InWallFace) < 2)
			{
				continue;
			}

			int typeIW = 0, norm_dirIW = 0;
			double pointIW[3], dirIW[3], boxIW[6], radiusIW, rad_dataIW;
			UF_MODL_ask_face_data(InWallFace->Tag(), &typeIW, pointIW, dirIW, boxIW, &radiusIW, &rad_dataIW, &norm_dirIW);
			std::vector<Edge*> IWEdges = InWallFace->GetEdges();

			if (norm_dirIW != -1 || radiusIW >= 35 || IWEdges.size() >= 20)
			{
				continue;
			}

			std::vector<Face*> InWallAdFaceVector;
			get_Adjacent_Faces(InWallFace, InWallAdFaceVector);

			std::vector<NXOpen::Face*> PlanerFaceVector_31;

			for (std::vector<Face*>::size_type j = 0; j != InWallAdFaceVector.size(); j++)
			{
				Face *AdjFace = InWallAdFaceVector[j];
				if (AdjFace->SolidFaceType() == Face::FaceTypePlanar)
				{
					PlanerFaceVector_31.push_back(AdjFace);
				}
			}

			RemoveDplicateFace(PlanerFaceVector_31);

			if (PlanerFaceVector_31.size() != 2)
			{
				continue;
			}

			Face* TopFace = NULL;
			Face* BottomFace = NULL;
			Face* OuterCylinderFace = NULL;
			Face* CircleFace = NULL;
			int TopFaceCandidateNum_31 = 0;

			for (int p = 0; p < 2; p++)
			{
				Face* CandidatePlanerFace = PlanerFaceVector_31[p];

				std::vector<Face*> PlanerAdFaceVector;
				get_Adjacent_Faces(CandidatePlanerFace, PlanerAdFaceVector);

				int OuterCylinderNum_31 = 0;
				Face* CandidateOuterCylinderFace = NULL;

				for (std::vector<Face*>::size_type j = 0; j != PlanerAdFaceVector.size(); j++)
				{
					Face *CandidateFace = PlanerAdFaceVector[j];

					if (CandidateFace == InWallFace)
					{
						continue;
					}

					if (CandidateFace->SolidFaceType() != Face::FaceTypeCylindrical)
					{
						continue;
					}

					int typeOC = 0, norm_dirOC = 0;
					double pointOC[3], dirOC[3], boxOC[6], radiusOC, rad_dataOC;
					UF_MODL_ask_face_data(CandidateFace->Tag(), &typeOC, pointOC, dirOC, boxOC, &radiusOC, &rad_dataOC, &norm_dirOC);

					if (norm_dirOC == 1)
					{
						OuterCylinderNum_31++;
						CandidateOuterCylinderFace = CandidateFace;
					}
				}

				if (OuterCylinderNum_31 != 1)
				{
					continue;
				}

				int typeOC2 = 0, norm_dirOC2 = 0;
				double pointOC2[3], dirOC2[3], boxOC2[6], radiusOC2, rad_dataOC2;
				UF_MODL_ask_face_data(CandidateOuterCylinderFace->Tag(), &typeOC2, pointOC2, dirOC2, boxOC2, &radiusOC2, &rad_dataOC2, &norm_dirOC2);

				Vector3d InnerDirVector(dirIW[0], dirIW[1], dirIW[2]);
				Vector3d OuterDirVector(dirOC2[0], dirOC2[1], dirOC2[2]);

				double AxisAngle = get_Angle_Two_vector3d(InnerDirVector, OuterDirVector);
				AxisAngle = AxisAngle / PI * 180;

				if (!(AxisAngle < 1 || AxisAngle > 179))
				{
					continue;
				}

				Vector3d Delta(pointOC2[0] - pointIW[0], pointOC2[1] - pointIW[1], pointOC2[2] - pointIW[2]);
				Vector3d Cross(Delta.Y * InnerDirVector.Z - Delta.Z * InnerDirVector.Y,
				               Delta.Z * InnerDirVector.X - Delta.X * InnerDirVector.Z,
				               Delta.X * InnerDirVector.Y - Delta.Y * InnerDirVector.X);
				double DirLength = sqrt(InnerDirVector.X * InnerDirVector.X + InnerDirVector.Y * InnerDirVector.Y + InnerDirVector.Z * InnerDirVector.Z);
				double CrossLength = sqrt(Cross.X * Cross.X + Cross.Y * Cross.Y + Cross.Z * Cross.Z);
				double AxisDistance = CrossLength / DirLength;

				if (!(AxisDistance < 0.01))
				{
					continue;
				}

				if (!(radiusOC2 > radiusIW && fabs(radiusOC2 - radiusIW) > 0.01))
				{
					continue;
				}

				std::vector<Face*> OuterCylinderAdFaceVector;
				get_Adjacent_Faces(CandidateOuterCylinderFace, OuterCylinderAdFaceVector);

				bool HasCircle_31 = false;
				Face* CandidateCircleFace = NULL;

				for (std::vector<Face*>::size_type j = 0; j != OuterCylinderAdFaceVector.size(); j++)
				{
					Face *AdjFace = OuterCylinderAdFaceVector[j];
					if (AdjFace != CandidatePlanerFace)
					{
						Face::FaceType adjType = AdjFace->SolidFaceType();
						if (adjType == Face::FaceTypeBlending)
						{
							HasCircle_31 = true;
							CandidateCircleFace = AdjFace;
							break;
						}
					}
				}

				if (!HasCircle_31)
				{
					continue;
				}

				TopFaceCandidateNum_31++;
				TopFace = CandidatePlanerFace;
				OuterCylinderFace = CandidateOuterCylinderFace;
				CircleFace = CandidateCircleFace;
			}

			if (TopFaceCandidateNum_31 != 1)
			{
				continue;
			}

			if (PlanerFaceVector_31[0] == TopFace)
			{
				BottomFace = PlanerFaceVector_31[1];
			}
			else
			{
				BottomFace = PlanerFaceVector_31[0];
			}

			if (TopFace == NULL || BottomFace == NULL || TopFace == BottomFace
				|| OuterCylinderFace == NULL || CircleFace == NULL)
			{
				continue;
			}

			WallThreadedMountingBossHole_31* Feature = new WallThreadedMountingBossHole_31;
			Feature->TopFaceVector.push_back(TopFace);
			Feature->InWallVector.push_back(InWallFace);
			Feature->BottomFaceVector.push_back(BottomFace);
			Feature->name = NULL;

			Feature_WallThreadedMountingBossHole_31.push_back(Feature);
		}

}



//--------------------------------------------31项目法兰四角孔识别--------------------------------------------
void FlangeCornerHoleRecognition_31(
    std::vector<NXOpen::Face*>& NonDirectionCylinderFaceVector_31,
    std::vector<NXOpen::Face*>& SealFace_FlangeCornerHole_31,
    std::vector<NXOpen::Face*>& UsedFlangeCylinderFaceVector_31
)
{
    for (std::vector<Face*>::size_type i = 0; i != NonDirectionCylinderFaceVector_31.size(); i++)
    {
        Face *SeedCylinderFace = NonDirectionCylinderFaceVector_31[i];

        if (Is_Face_in_lpFace(SeedCylinderFace, UsedFlangeCylinderFaceVector_31) != -1)
        {
            continue;
        }

        if (SeedCylinderFace->SolidFaceType() != Face::FaceTypeCylindrical)
        {
            continue;
        }

        int type = 0, norm_dir = 0;
        double point[3], dir[3], box[6], radius, rad_data;
        UF_MODL_ask_face_data(SeedCylinderFace->Tag(), &type, point, dir, box, &radius, &rad_data, &norm_dir);

        if (norm_dir != -1)
        {
            continue;
        }

        if (Get_FullCircle_Num1(SeedCylinderFace) < 2)
        {
            continue;
        }

        std::vector<Edge*> SeedEdges = SeedCylinderFace->GetEdges();
        if (radius >= 35 || SeedEdges.size() >= 20)
        {
            continue;
        }

        std::vector<Face*> SeedAd_FaceVector;
        get_Adjacent_Faces(SeedCylinderFace, SeedAd_FaceVector);

        std::vector<Face*> PlanerFaceVector;
        for (std::vector<Face*>::size_type j = 0; j != SeedAd_FaceVector.size(); j++)
        {
            Face *AdjFace = SeedAd_FaceVector[j];
            if (AdjFace->SolidFaceType() == Face::FaceTypePlanar)
            {
                PlanerFaceVector.push_back(AdjFace);
            }
        }

        RemoveDplicateFace(PlanerFaceVector);

        if (PlanerFaceVector.size() != 2)
        {
            continue;
        }

        Face *TopFace = NULL;
        Face *BottomFace = NULL;

        for (int p = 0; p < 2; p++)
        {
            Face *TestPlane = PlanerFaceVector[p];

            std::vector<Face*> TestPlaneAd_FaceVector;
            get_Adjacent_Faces(TestPlane, TestPlaneAd_FaceVector);
            RemoveDplicateFace(TestPlaneAd_FaceVector);

            std::vector<Face*> FullCircleCylinderVector;
            for (std::vector<Face*>::size_type j = 0; j != TestPlaneAd_FaceVector.size(); j++)
            {
                Face *AdjFace = TestPlaneAd_FaceVector[j];

                if (AdjFace->SolidFaceType() != Face::FaceTypeCylindrical)
                {
                    continue;
                }

                int atype = 0, anorm_dir = 0;
                double apoint[3], adir[3], abox[6], aradius, arad_data;
                UF_MODL_ask_face_data(AdjFace->Tag(), &atype, apoint, adir, abox, &aradius, &arad_data, &anorm_dir);

                if (anorm_dir != -1)
                {
                    continue;
                }

                if (Get_FullCircle_Num1(AdjFace) < 2)
                {
                    continue;
                }

                if (fabs(aradius - radius) < 0.01)
                {
                    FullCircleCylinderVector.push_back(AdjFace);
                }
            }

            RemoveDplicateFace(FullCircleCylinderVector);

            if (FullCircleCylinderVector.size() == 4)
            {
                if (Is_Face_in_lpFace(SeedCylinderFace, FullCircleCylinderVector) != -1)
                {
                    TopFace = TestPlane;
                    BottomFace = PlanerFaceVector[1 - p];
                    break;
                }
            }
        }

        if (TopFace == NULL || BottomFace == NULL)
        {
            continue;
        }

        std::vector<Face*> TopAd_FaceVector;
        get_Adjacent_Faces(TopFace, TopAd_FaceVector);
        RemoveDplicateFace(TopAd_FaceVector);

        std::vector<Face*> FourCylinderVector;
        for (std::vector<Face*>::size_type j = 0; j != TopAd_FaceVector.size(); j++)
        {
            Face *AdjFace = TopAd_FaceVector[j];

            if (AdjFace->SolidFaceType() != Face::FaceTypeCylindrical)
            {
                continue;
            }

            int atype = 0, anorm_dir = 0;
            double apoint[3], adir[3], abox[6], aradius, arad_data;
            UF_MODL_ask_face_data(AdjFace->Tag(), &atype, apoint, adir, abox, &aradius, &arad_data, &anorm_dir);

            if (anorm_dir != -1 || Get_FullCircle_Num1(AdjFace) < 2)
            {
                continue;
            }

            if (fabs(aradius - radius) < 0.01)
            {
                FourCylinderVector.push_back(AdjFace);
            }
        }

        RemoveDplicateFace(FourCylinderVector);

        for (std::vector<Face*>::size_type j = 0; j != FourCylinderVector.size(); j++)
        {
            UsedFlangeCylinderFaceVector_31.push_back(FourCylinderVector[j]);
        }

        SealFace_FlangeCornerHole_31.push_back(SeedCylinderFace);
    }
}

//--------------------------------------------31项目法兰四角孔创建--------------------------------------------
void CreateFlangeCornerHoleFeature_31(
    const std::vector<NXOpen::Face*>& SealFace_FlangeCornerHole_31,
    std::vector<FlangeCornerHole_31*>& Feature_FlangeCornerHole_31
)
{
    for (std::vector<Face*>::size_type i = 0; i != SealFace_FlangeCornerHole_31.size(); i++)
    {
        Face *SeedCylinderFace = SealFace_FlangeCornerHole_31[i];

        int type = 0, norm_dir = 0;
        double point[3], dir[3], box[6], radius, rad_data;
        UF_MODL_ask_face_data(SeedCylinderFace->Tag(), &type, point, dir, box, &radius, &rad_data, &norm_dir);

        std::vector<Face*> SeedAd_FaceVector;
        get_Adjacent_Faces(SeedCylinderFace, SeedAd_FaceVector);

        std::vector<Face*> PlanerFaceVector;
        for (std::vector<Face*>::size_type j = 0; j != SeedAd_FaceVector.size(); j++)
        {
            Face *AdjFace = SeedAd_FaceVector[j];
            if (AdjFace->SolidFaceType() == Face::FaceTypePlanar)
            {
                PlanerFaceVector.push_back(AdjFace);
            }
        }

        RemoveDplicateFace(PlanerFaceVector);

        if (PlanerFaceVector.size() != 2)
        {
            continue;
        }

        Face *TopFace = NULL;
        Face *BottomFace = NULL;
        std::vector<Face*> FourCylinderVector;

        for (int p = 0; p < 2; p++)
        {
            Face *TestPlane = PlanerFaceVector[p];

            std::vector<Face*> TestPlaneAd_FaceVector;
            get_Adjacent_Faces(TestPlane, TestPlaneAd_FaceVector);
            RemoveDplicateFace(TestPlaneAd_FaceVector);

            std::vector<Face*> FullCircleCylinderVector;
            for (std::vector<Face*>::size_type j = 0; j != TestPlaneAd_FaceVector.size(); j++)
            {
                Face *AdjFace = TestPlaneAd_FaceVector[j];

                if (AdjFace->SolidFaceType() != Face::FaceTypeCylindrical)
                {
                    continue;
                }

                int atype = 0, anorm_dir = 0;
                double apoint[3], adir[3], abox[6], aradius, arad_data;
                UF_MODL_ask_face_data(AdjFace->Tag(), &atype, apoint, adir, abox, &aradius, &arad_data, &anorm_dir);

                if (anorm_dir != -1 || Get_FullCircle_Num1(AdjFace) < 2)
                {
                    continue;
                }

                if (fabs(aradius - radius) < 0.01)
                {
                    FullCircleCylinderVector.push_back(AdjFace);
                }
            }

            RemoveDplicateFace(FullCircleCylinderVector);

            if (FullCircleCylinderVector.size() == 4)
            {
                TopFace = TestPlane;
                BottomFace = PlanerFaceVector[1 - p];
                FourCylinderVector = FullCircleCylinderVector;
                break;
            }
        }

        if (TopFace == NULL || BottomFace == NULL || FourCylinderVector.size() != 4)
        {
            continue;
        }

        for (std::vector<Face*>::size_type j = 0; j != FourCylinderVector.size(); j++)
        {
            //为每个圆柱面寻找其独立底面。
            Face *EachCylinder = FourCylinderVector[j];
            std::vector<Face*> CylAd_FaceVector;
            get_Adjacent_Faces(EachCylinder, CylAd_FaceVector);
            Face *OwnBottomFace = NULL;
            for (std::vector<Face*>::size_type k = 0; k != CylAd_FaceVector.size(); k++)
            {
                Face *F = CylAd_FaceVector[k];
                if (F->SolidFaceType() == Face::FaceTypePlanar && F->Tag() != TopFace->Tag())
                {
                    OwnBottomFace = F;
                    break;
                }
            }
            if (OwnBottomFace == NULL)
            {
                OwnBottomFace = BottomFace;
            }

            FlangeCornerHole_31* Feature = new FlangeCornerHole_31;
            Feature->TopFaceVector.push_back(TopFace);
            Feature->InWallVector.push_back(EachCylinder);
            Feature->BottomFaceVector.push_back(OwnBottomFace);
            Feature->name = NULL;

            Feature_FlangeCornerHole_31.push_back(Feature);
        }
    }
}


//--------------------------------------------31项目法兰中心孔识别--------------------------------------------
void FlangeCenterHoleRecognition_31(
    const std::vector<NXOpen::Face*>& LeftSealHole_FaceVector1,
    const std::vector<FlangeCornerHole_31*>& Feature_FlangeCornerHole_31,
    std::vector<NXOpen::Face*>& UsedFlangeCylinderFaceVector_31,
    std::vector<FlangeCenterHole_31>& SealFeature_FlangeCenterHole_31
)
{
    auto IsTransitionFace_31 = [](Face* CandidateFace_31) -> bool
    {
        if (CandidateFace_31 == NULL)
        {
            return false;
        }
        Face::FaceType CandidateType_31 = CandidateFace_31->SolidFaceType();
        return CandidateType_31 == Face::FaceTypeSurfaceOfRevolution ||
            CandidateType_31 == Face::FaceTypeConical;
    };

    auto IsCylinderWithNorm_31 = [](Face* CandidateFace_31, int ExpectedNormDir_31) -> bool
    {
        if (CandidateFace_31 == NULL ||
            CandidateFace_31->SolidFaceType() != Face::FaceTypeCylindrical)
        {
            return false;
        }
        int FaceType_31 = 0, FaceNormDir_31 = 0;
        double FacePoint_31[3], FaceDir_31[3], FaceBox_31[6];
        double FaceRadius_31, FaceRadData_31;
        UF_MODL_ask_face_data(CandidateFace_31->Tag(), &FaceType_31,
            FacePoint_31, FaceDir_31, FaceBox_31,
            &FaceRadius_31, &FaceRadData_31, &FaceNormDir_31);
        return FaceNormDir_31 == ExpectedNormDir_31;
    };

    auto IsFaceInLeftVector_31 = [&LeftSealHole_FaceVector1](Face* CandidateFace_31) -> bool
    {
        if (CandidateFace_31 == NULL)
        {
            return false;
        }
        for (std::vector<Face*>::size_type i = 0; i != LeftSealHole_FaceVector1.size(); i++)
        {
            if (LeftSealHole_FaceVector1[i] != NULL &&
                LeftSealHole_FaceVector1[i]->Tag() == CandidateFace_31->Tag())
            {
                return true;
            }
        }
        return false;
    };

    // 完整圆柱面在某一参数方向上闭合，不依赖完整圆边数量或半径数据。
    auto IsFullCylinderByUV_31 = [](Face* CandidateFace_31) -> bool
    {
        if (CandidateFace_31 == NULL ||
            CandidateFace_31->SolidFaceType() != Face::FaceTypeCylindrical)
        {
            return false;
        }
        if (Get_FullCircle_Num1(CandidateFace_31) >= 1)
        {
            return true;
        }

        double UVRange_31[4] = { 0.0, 0.0, 0.0, 0.0 };
        if (UF_MODL_ask_face_uv_minmax(CandidateFace_31->Tag(), UVRange_31) != 0)
        {
            return false;
        }

        const double SampleRatio_31[3] = { 0.2, 0.5, 0.8 };
        const double PointToleranceSquare_31 = 0.0001;
        const double NormalDotTolerance_31 = 0.999;

        for (int ClosedDirection_31 = 0; ClosedDirection_31 < 2; ClosedDirection_31++)
        {
            bool IsClosed_31 = true;
            for (int SampleIndex_31 = 0; SampleIndex_31 < 3; SampleIndex_31++)
            {
                double ParamStart_31[2];
                double ParamEnd_31[2];
                if (ClosedDirection_31 == 0)
                {
                    double SampleV_31 = UVRange_31[2] +
                        (UVRange_31[3] - UVRange_31[2]) * SampleRatio_31[SampleIndex_31];
                    ParamStart_31[0] = UVRange_31[0];
                    ParamStart_31[1] = SampleV_31;
                    ParamEnd_31[0] = UVRange_31[1];
                    ParamEnd_31[1] = SampleV_31;
                }
                else
                {
                    double SampleU_31 = UVRange_31[0] +
                        (UVRange_31[1] - UVRange_31[0]) * SampleRatio_31[SampleIndex_31];
                    ParamStart_31[0] = SampleU_31;
                    ParamStart_31[1] = UVRange_31[2];
                    ParamEnd_31[0] = SampleU_31;
                    ParamEnd_31[1] = UVRange_31[3];
                }

                double StartPoint_31[3], StartU1_31[3], StartV1_31[3];
                double StartU2_31[3], StartV2_31[3], StartNormal_31[3], StartRadii_31[2];
                double EndPoint_31[3], EndU1_31[3], EndV1_31[3];
                double EndU2_31[3], EndV2_31[3], EndNormal_31[3], EndRadii_31[2];
                if (UF_MODL_ask_face_props(CandidateFace_31->Tag(), ParamStart_31,
                    StartPoint_31, StartU1_31, StartV1_31, StartU2_31, StartV2_31,
                    StartNormal_31, StartRadii_31) != 0 ||
                    UF_MODL_ask_face_props(CandidateFace_31->Tag(), ParamEnd_31,
                        EndPoint_31, EndU1_31, EndV1_31, EndU2_31, EndV2_31,
                        EndNormal_31, EndRadii_31) != 0)
                {
                    IsClosed_31 = false;
                    break;
                }

                double DX_31 = StartPoint_31[0] - EndPoint_31[0];
                double DY_31 = StartPoint_31[1] - EndPoint_31[1];
                double DZ_31 = StartPoint_31[2] - EndPoint_31[2];
                double PointDistanceSquare_31 = DX_31 * DX_31 + DY_31 * DY_31 + DZ_31 * DZ_31;
                double NormalDot_31 = StartNormal_31[0] * EndNormal_31[0] +
                    StartNormal_31[1] * EndNormal_31[1] +
                    StartNormal_31[2] * EndNormal_31[2];
                if (PointDistanceSquare_31 > PointToleranceSquare_31 ||
                    fabs(NormalDot_31) < NormalDotTolerance_31)
                {
                    IsClosed_31 = false;
                    break;
                }
            }
            if (IsClosed_31)
            {
                return true;
            }
        }
        return false;
    };

    std::vector<Face*> RecognizedFlangeCornerCylinderFaceVector_31;
    std::vector<Face*> FlangePlanerCandidateVector_31;
    for (std::vector<FlangeCornerHole_31*>::size_type i = 0;
        i != Feature_FlangeCornerHole_31.size(); i++)
    {
        FlangeCornerHole_31* CornerFeature_31 = Feature_FlangeCornerHole_31[i];
        if (CornerFeature_31 == NULL)
        {
            continue;
        }
        for (std::vector<Face*>::size_type j = 0;
            j != CornerFeature_31->InWallVector.size(); j++)
        {
            RecognizedFlangeCornerCylinderFaceVector_31.push_back(
                CornerFeature_31->InWallVector[j]);
        }
        for (std::vector<Face*>::size_type j = 0;
            j != CornerFeature_31->TopFaceVector.size(); j++)
        {
            FlangePlanerCandidateVector_31.push_back(CornerFeature_31->TopFaceVector[j]);
        }
    }
    RemoveDplicateFace(RecognizedFlangeCornerCylinderFaceVector_31);
    RemoveDplicateFace(FlangePlanerCandidateVector_31);

    // 只保留恰好与四个已识别完整法兰四角孔圆柱面相邻的平面。
    std::vector<Face*> FlangePlanerPVector_31;
    for (std::vector<Face*>::size_type i = 0; i != FlangePlanerCandidateVector_31.size(); i++)
    {
        Face* CandidatePlanerP_31 = FlangePlanerCandidateVector_31[i];
        if (CandidatePlanerP_31 == NULL ||
            CandidatePlanerP_31->SolidFaceType() != Face::FaceTypePlanar)
        {
            continue;
        }
        std::vector<Face*> PAdjacentFaceVector_31;
        std::vector<Face*> ValidCornerCylinderVector_31;
        get_Adjacent_Faces(CandidatePlanerP_31, PAdjacentFaceVector_31);
        RemoveDplicateFace(PAdjacentFaceVector_31);
        for (std::vector<Face*>::size_type j = 0; j != PAdjacentFaceVector_31.size(); j++)
        {
            Face* AdjacentFace_31 = PAdjacentFaceVector_31[j];
            if (Is_Face_in_lpFace(AdjacentFace_31,
                    RecognizedFlangeCornerCylinderFaceVector_31) == -1 ||
                !IsCylinderWithNorm_31(AdjacentFace_31, -1) ||
                Get_FullCircle_Num1(AdjacentFace_31) < 2)
            {
                continue;
            }
            ValidCornerCylinderVector_31.push_back(AdjacentFace_31);
        }
        RemoveDplicateFace(ValidCornerCylinderVector_31);
        if (ValidCornerCylinderVector_31.size() == 4)
        {
            FlangePlanerPVector_31.push_back(CandidatePlanerP_31);
        }
    }
    RemoveDplicateFace(FlangePlanerPVector_31);

    struct CenterCandidate_31
    {
        Face* TopFaceA_31;
        Face* SeedCylinderFace_31;
        Face* InnerCylinderFace_31;
        Face* OuterCylinderFace_31;
        Face* MiddlePlanerFace_31;
        std::vector<Face*> TransitionFaceVector_31;
        int PathPriority_31;
    };

    std::vector<Face*> UsedFlangePlanerFaceVector_31;
    for (std::vector<Face*>::size_type p = 0; p != FlangePlanerPVector_31.size(); p++)
    {
        Face* FlangePlanerP_31 = FlangePlanerPVector_31[p];
        if (Is_Face_in_lpFace(FlangePlanerP_31, UsedFlangePlanerFaceVector_31) != -1)
        {
            continue;
        }

        std::vector<CenterCandidate_31> CenterCandidateVector_31;
        auto AddCandidatesFromA_31 = [&](Face* TopFaceA_31,
            Face* InnerCylinderFace_31,
            Face* OuterCylinderFace_31,
            Face* MiddlePlanerFace_31,
            const std::vector<Face*>& TransitionFaceVector_31,
            int PathPriority_31)
        {
            if (TopFaceA_31 == NULL ||
                TopFaceA_31->SolidFaceType() != Face::FaceTypePlanar ||
                TopFaceA_31->Tag() == FlangePlanerP_31->Tag())
            {
                return;
            }
            std::vector<Face*> AAdjacentFaceVector_31;
            get_Adjacent_Faces(TopFaceA_31, AAdjacentFaceVector_31);
            RemoveDplicateFace(AAdjacentFaceVector_31);
            for (std::vector<Face*>::size_type i = 0; i != AAdjacentFaceVector_31.size(); i++)
            {
                Face* SeedCylinderFace_31 = AAdjacentFaceVector_31[i];
                if (!IsFaceInLeftVector_31(SeedCylinderFace_31))
                {
                    continue;
                }
                if (Is_Face_in_lpFace(SeedCylinderFace_31,
                        RecognizedFlangeCornerCylinderFaceVector_31) != -1 ||
                    SeedCylinderFace_31->Tag() == InnerCylinderFace_31->Tag() ||
                    (OuterCylinderFace_31 != NULL &&
                        SeedCylinderFace_31->Tag() == OuterCylinderFace_31->Tag()))
                {
                    continue;
                }
                if (!IsCylinderWithNorm_31(SeedCylinderFace_31, -1))
                {
                    continue;
                }

                if (!IsFullCylinderByUV_31(SeedCylinderFace_31))
                {
                    continue;
                }
                int ExistingIndex_31 = -1;
                for (std::vector<CenterCandidate_31>::size_type c = 0;
                    c != CenterCandidateVector_31.size(); c++)
                {
                    if (CenterCandidateVector_31[c].SeedCylinderFace_31->Tag() ==
                        SeedCylinderFace_31->Tag())
                    {
                        ExistingIndex_31 = (int)c;
                        break;
                    }
                }

                CenterCandidate_31 Candidate_31;
                Candidate_31.TopFaceA_31 = TopFaceA_31;
                Candidate_31.SeedCylinderFace_31 = SeedCylinderFace_31;
                Candidate_31.InnerCylinderFace_31 = InnerCylinderFace_31;
                Candidate_31.OuterCylinderFace_31 = OuterCylinderFace_31;
                Candidate_31.MiddlePlanerFace_31 = MiddlePlanerFace_31;
                Candidate_31.TransitionFaceVector_31 = TransitionFaceVector_31;
                Candidate_31.PathPriority_31 = PathPriority_31;

                if (ExistingIndex_31 == -1)
                {
                    CenterCandidateVector_31.push_back(Candidate_31);
                }
                else if (PathPriority_31 <
                    CenterCandidateVector_31[ExistingIndex_31].PathPriority_31)
                {
                    CenterCandidateVector_31[ExistingIndex_31] = Candidate_31;
                }
            }
        };

        std::vector<Face*> PAdjacentFaceVector_31;
        get_Adjacent_Faces(FlangePlanerP_31, PAdjacentFaceVector_31);
        RemoveDplicateFace(PAdjacentFaceVector_31);

        // 反向检查9-1路径：P-T4-内圆柱-T3-中间平面-T2-外圆柱-T1-A。
        for (std::vector<Face*>::size_type i1 = 0; i1 != PAdjacentFaceVector_31.size(); i1++)
        {
            Face* T4_31 = PAdjacentFaceVector_31[i1];
            if (!IsTransitionFace_31(T4_31)) continue;
            std::vector<Face*> V2_31; get_Adjacent_Faces(T4_31, V2_31); RemoveDplicateFace(V2_31);
            for (std::vector<Face*>::size_type i2 = 0; i2 != V2_31.size(); i2++)
            {
                Face* Inner_31 = V2_31[i2];
                if (!IsCylinderWithNorm_31(Inner_31, -1) ||
                    Is_Face_in_lpFace(Inner_31, RecognizedFlangeCornerCylinderFaceVector_31) != -1) continue;
                std::vector<Face*> V3_31; get_Adjacent_Faces(Inner_31, V3_31); RemoveDplicateFace(V3_31);
                for (std::vector<Face*>::size_type i3 = 0; i3 != V3_31.size(); i3++)
                {
                    Face* T3_31 = V3_31[i3];
                    if (T3_31->Tag() == T4_31->Tag() || !IsTransitionFace_31(T3_31)) continue;
                    std::vector<Face*> V4_31; get_Adjacent_Faces(T3_31, V4_31); RemoveDplicateFace(V4_31);
                    for (std::vector<Face*>::size_type i4 = 0; i4 != V4_31.size(); i4++)
                    {
                        Face* Middle_31 = V4_31[i4];
                        if (Middle_31->Tag() == Inner_31->Tag() ||
                            Middle_31->Tag() == FlangePlanerP_31->Tag() ||
                            Middle_31->SolidFaceType() != Face::FaceTypePlanar) continue;
                        std::vector<Face*> V5_31; get_Adjacent_Faces(Middle_31, V5_31); RemoveDplicateFace(V5_31);
                        for (std::vector<Face*>::size_type i5 = 0; i5 != V5_31.size(); i5++)
                        {
                            Face* T2_31 = V5_31[i5];
                            if (T2_31->Tag() == T3_31->Tag() ||
                                T2_31->Tag() == T4_31->Tag() || !IsTransitionFace_31(T2_31)) continue;
                            std::vector<Face*> V6_31; get_Adjacent_Faces(T2_31, V6_31); RemoveDplicateFace(V6_31);
                            for (std::vector<Face*>::size_type i6 = 0; i6 != V6_31.size(); i6++)
                            {
                                Face* Outer_31 = V6_31[i6];
                                if (Outer_31->Tag() == Inner_31->Tag() ||
                                    !IsCylinderWithNorm_31(Outer_31, 1)) continue;
                                std::vector<Face*> V7_31; get_Adjacent_Faces(Outer_31, V7_31); RemoveDplicateFace(V7_31);
                                for (std::vector<Face*>::size_type i7 = 0; i7 != V7_31.size(); i7++)
                                {
                                    Face* T1_31 = V7_31[i7];
                                    if (T1_31->Tag() == T2_31->Tag() ||
                                        T1_31->Tag() == T3_31->Tag() ||
                                        T1_31->Tag() == T4_31->Tag() || !IsTransitionFace_31(T1_31)) continue;
                                    std::vector<Face*> V8_31; get_Adjacent_Faces(T1_31, V8_31); RemoveDplicateFace(V8_31);
                                    for (std::vector<Face*>::size_type i8 = 0; i8 != V8_31.size(); i8++)
                                    {
                                        Face* A_31 = V8_31[i8];
                                        if (A_31->Tag() == Outer_31->Tag()) continue;
                                        std::vector<Face*> TV_31;
                                        TV_31.push_back(T1_31); TV_31.push_back(T2_31);
                                        TV_31.push_back(T3_31); TV_31.push_back(T4_31);
                                        AddCandidatesFromA_31(A_31, Inner_31, Outer_31, Middle_31, TV_31, 1);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }

        // 反向检查9-2路径：P-内圆柱-T2-中间平面-T1-外圆柱-A。
        for (std::vector<Face*>::size_type i1 = 0; i1 != PAdjacentFaceVector_31.size(); i1++)
        {
            Face* Inner_31 = PAdjacentFaceVector_31[i1];
            if (!IsCylinderWithNorm_31(Inner_31, -1) ||
                Is_Face_in_lpFace(Inner_31, RecognizedFlangeCornerCylinderFaceVector_31) != -1) continue;
            std::vector<Face*> V2_31; get_Adjacent_Faces(Inner_31, V2_31); RemoveDplicateFace(V2_31);
            for (std::vector<Face*>::size_type i2 = 0; i2 != V2_31.size(); i2++)
            {
                Face* T2_31 = V2_31[i2];
                if (!IsTransitionFace_31(T2_31)) continue;
                std::vector<Face*> V3_31; get_Adjacent_Faces(T2_31, V3_31); RemoveDplicateFace(V3_31);
                for (std::vector<Face*>::size_type i3 = 0; i3 != V3_31.size(); i3++)
                {
                    Face* Middle_31 = V3_31[i3];
                    if (Middle_31->Tag() == Inner_31->Tag() ||
                        Middle_31->Tag() == FlangePlanerP_31->Tag() ||
                        Middle_31->SolidFaceType() != Face::FaceTypePlanar) continue;
                    std::vector<Face*> V4_31; get_Adjacent_Faces(Middle_31, V4_31); RemoveDplicateFace(V4_31);
                    for (std::vector<Face*>::size_type i4 = 0; i4 != V4_31.size(); i4++)
                    {
                        Face* T1_31 = V4_31[i4];
                        if (T1_31->Tag() == T2_31->Tag() ||
                            !IsTransitionFace_31(T1_31)) continue;
                        std::vector<Face*> V5_31; get_Adjacent_Faces(T1_31, V5_31); RemoveDplicateFace(V5_31);
                        for (std::vector<Face*>::size_type i5 = 0; i5 != V5_31.size(); i5++)
                        {
                            Face* Outer_31 = V5_31[i5];
                            if (Outer_31->Tag() == Middle_31->Tag() ||
                                !IsCylinderWithNorm_31(Outer_31, 1)) continue;
                            std::vector<Face*> V6_31; get_Adjacent_Faces(Outer_31, V6_31); RemoveDplicateFace(V6_31);
                            for (std::vector<Face*>::size_type i6 = 0; i6 != V6_31.size(); i6++)
                            {
                                Face* A_31 = V6_31[i6];
                                if (A_31->Tag() == T1_31->Tag()) continue;
                                std::vector<Face*> TV_31;
                                TV_31.push_back(T1_31); TV_31.push_back(T2_31);
                                AddCandidatesFromA_31(A_31, Inner_31, Outer_31, Middle_31, TV_31, 2);
                            }
                        }
                    }
                }
            }
        }

        // 反向检查9-3路径：P-内圆柱-过渡面-A。
        for (std::vector<Face*>::size_type i1 = 0; i1 != PAdjacentFaceVector_31.size(); i1++)
        {
            Face* Inner_31 = PAdjacentFaceVector_31[i1];
            if (!IsCylinderWithNorm_31(Inner_31, -1) ||
                Is_Face_in_lpFace(Inner_31, RecognizedFlangeCornerCylinderFaceVector_31) != -1) continue;
            std::vector<Face*> V2_31; get_Adjacent_Faces(Inner_31, V2_31); RemoveDplicateFace(V2_31);
            for (std::vector<Face*>::size_type i2 = 0; i2 != V2_31.size(); i2++)
            {
                Face* T_31 = V2_31[i2];
                if (!IsTransitionFace_31(T_31)) continue;
                std::vector<Face*> V3_31; get_Adjacent_Faces(T_31, V3_31); RemoveDplicateFace(V3_31);
                for (std::vector<Face*>::size_type i3 = 0; i3 != V3_31.size(); i3++)
                {
                    Face* A_31 = V3_31[i3];
                    if (A_31->Tag() == Inner_31->Tag()) continue;
                    std::vector<Face*> TV_31; TV_31.push_back(T_31);
                    AddCandidatesFromA_31(A_31, Inner_31, NULL, NULL, TV_31, 3);
                }
            }
        }

        // 每个法兰平面只允许对应一个唯一的中心孔种子面。
        if (CenterCandidateVector_31.size() != 1)
        {
            continue;
        }
        CenterCandidate_31& Candidate_31 = CenterCandidateVector_31[0];
        FlangeCenterHole_31 SealFeature_31;
        SealFeature_31.TopFaceVector.push_back(Candidate_31.TopFaceA_31);
        SealFeature_31.SeedCylinderVector.push_back(Candidate_31.SeedCylinderFace_31);
        SealFeature_31.TransitionFaceVector = Candidate_31.TransitionFaceVector_31;
        if (Candidate_31.OuterCylinderFace_31 != NULL)
        {
            SealFeature_31.OuterCylinderVector.push_back(Candidate_31.OuterCylinderFace_31);
        }
        if (Candidate_31.MiddlePlanerFace_31 != NULL)
        {
            SealFeature_31.MiddlePlanerVector.push_back(Candidate_31.MiddlePlanerFace_31);
        }
        SealFeature_31.InnerCylinderVector.push_back(Candidate_31.InnerCylinderFace_31);
        SealFeature_31.FlangePlanerVector.push_back(FlangePlanerP_31);
        RemoveDplicateFace(SealFeature_31.TopFaceVector);
        RemoveDplicateFace(SealFeature_31.SeedCylinderVector);
        RemoveDplicateFace(SealFeature_31.TransitionFaceVector);
        RemoveDplicateFace(SealFeature_31.OuterCylinderVector);
        RemoveDplicateFace(SealFeature_31.MiddlePlanerVector);
        RemoveDplicateFace(SealFeature_31.InnerCylinderVector);
        RemoveDplicateFace(SealFeature_31.FlangePlanerVector);
        SealFeature_31.name = NULL;
        SealFeature_FlangeCenterHole_31.push_back(SealFeature_31);
        UsedFlangePlanerFaceVector_31.push_back(FlangePlanerP_31);
        UsedFlangeCylinderFaceVector_31.push_back(Candidate_31.SeedCylinderFace_31);
        UsedFlangeCylinderFaceVector_31.push_back(Candidate_31.InnerCylinderFace_31);
        if (Candidate_31.OuterCylinderFace_31 != NULL)
        {
            UsedFlangeCylinderFaceVector_31.push_back(Candidate_31.OuterCylinderFace_31);
        }
        RemoveDplicateFace(UsedFlangePlanerFaceVector_31);
        RemoveDplicateFace(UsedFlangeCylinderFaceVector_31);
    }
}

//--------------------------------------------31项目法兰中心孔创建--------------------------------------------
void CreateFlangeCenterHoleFeature_31(
    const std::vector<FlangeCenterHole_31>& SealFeature_FlangeCenterHole_31,
    std::vector<FlangeCenterHole_31*>& Feature_FlangeCenterHole_31
)
{
    for (std::vector<FlangeCenterHole_31>::const_iterator iter_31 = SealFeature_FlangeCenterHole_31.begin();
        iter_31 != SealFeature_FlangeCenterHole_31.end(); iter_31++)
    {
        FlangeCenterHole_31* Feature_31 = new FlangeCenterHole_31;
        Feature_31->TopFaceVector = iter_31->TopFaceVector;
        Feature_31->SeedCylinderVector = iter_31->SeedCylinderVector;
        Feature_31->TransitionFaceVector = iter_31->TransitionFaceVector;
        Feature_31->OuterCylinderVector = iter_31->OuterCylinderVector;
        Feature_31->MiddlePlanerVector = iter_31->MiddlePlanerVector;
        Feature_31->InnerCylinderVector = iter_31->InnerCylinderVector;
        Feature_31->FlangePlanerVector = iter_31->FlangePlanerVector;
        Feature_31->name = NULL;
        Feature_FlangeCenterHole_31.push_back(Feature_31);
    }
}









//^^^-----------------------------------------31项目--------------------------------------------


//识别壁面和筋面的孔
void WallAndRibMillRecognition(std::vector<Face*>AllFaces, std::vector<Face*>&LeftSealHole_FaceVector
	, std::vector<Face*>&SealFace_WallNormalHole, std::vector<Face*>&SealFace_WallCircleCombineHole
	, std::vector<Face*>&SealFace_RibCombineHole)
{
	//===============================DEFINE PROGRESS Begin===================================================================
	//char *library_name = "D:\\ug10\\UGII\\libdisp.dll";
	//typedef void(*create_progress_bar)(int v1, bool v2, long *v3);//定义传参
	//create_progress_bar MT_create_progress_bar = NULL;
	//UF_load_library(library_name, "?MT_create_progress_bar@@YA_NH_NPEAJ@Z", (UF_load_f_p_t *)&MT_create_progress_bar);
	//typedef void(*set_progress_pos)(long *v1, int v2);//定义传参
	//set_progress_pos MT_set_progress_pos = NULL;
	//UF_load_library(library_name, "?MT_set_progress_pos@@YAXPEAJH@Z", (UF_load_f_p_t *)&MT_set_progress_pos);
	//typedef void(*show_progress_bar)(long *v1);//定义传参
	//show_progress_bar MT_show_progress_bar = NULL;
	//UF_load_library(library_name, "?MT_show_progress_bar@@YAXPEAJ@Z", (UF_load_f_p_t *)&MT_show_progress_bar);
	//typedef void(*set_progress_range)(long *v1, int v2, int v3);//定义传参
	//set_progress_range MT_set_progress_range = NULL;
	//UF_load_library(library_name, "?MT_set_progress_range@@YAXPEAJHH@Z", (UF_load_f_p_t *)&MT_set_progress_range);
	//typedef __int64(*ask_progress_cue_context)(void);//定义传参
	//ask_progress_cue_context MT_ask_progress_cue_context = NULL;
	//UF_load_library(library_name, "?MT_ask_progress_cue_context@@YAHXZ", (UF_load_f_p_t *)&MT_ask_progress_cue_context);
	//typedef __int64(*delete_progress_bar)(long *v1);//定义传参
	//delete_progress_bar MT_delete_progress_bar = NULL;
	//UF_load_library(library_name, "?MT_delete_progress_bar@@YAXPEAJ@Z", (UF_load_f_p_t *)&MT_delete_progress_bar);
	//typedef __int64(*set_progress_text)(long *v1, char *v2, bool v3);//定义传参
	//set_progress_text MT_set_progress_text = NULL;
	//UF_load_library(library_name, "?MT_set_progress_text@@YAXPEAJPEAD_N@Z", (UF_load_f_p_t *)&MT_set_progress_text);
	//if (MT_ask_progress_cue_context == NULL || MT_create_progress_bar == NULL || MT_show_progress_bar == NULL
	//	|| MT_set_progress_text == NULL || MT_set_progress_range == NULL || MT_set_progress_pos == NULL
	//	|| MT_delete_progress_bar == NULL)
	//{
	//	uc1601("进度条报错提示", 1);
	//	return;
	//}

	//__int64 cc = MT_ask_progress_cue_context();
	//long aa = 0;
	//MT_create_progress_bar(cc, true, &aa);//true和false控制是否显示百分比数字
	//MT_show_progress_bar(&aa);
	//MT_set_progress_text(&aa, "Loading", true);//此处用中文好像不显示

	//int num0=AllFaces.size()-1;
	//MT_set_progress_range(&aa, 0, num0);
	//int NowNum=0;
	//===============================DEFINE PROGRESS END===================================================================
	for (std::vector<Face*>::size_type i = 0; i != AllFaces.size(); i++)
	{
		/*MT_set_progress_pos(&aa, NowNum++);*/
		/*UF_UI_set_status("壁面和筋面孔特征识别");*/
		Face*EachFace;
		EachFace = AllFaces[i];

		

		std::vector<Face*>EachAd_FaceVector;
		get_Adjacent_Faces(EachFace, EachAd_FaceVector); //得到当前面的相邻面

		int type = 0, type1 = 0;       //判断面类型
		int norm_dir = 0, norm_dir1 = 0;   //-1=外R，0=内R
		double point[3], point1[3];  //轴中心 点
		double dir[3], dir1[3];    //轴方向
		double box[6], box1[6];    //极点坐标
		double radius, radius1;    //半径 圆锥=最小半径 + 最大半径 /2
		double rad_data, rad_data1;

		UF_MODL_ask_face_data(EachAd_FaceVector[0]->Tag(), &type, point, dir, box, &radius, &rad_data, &norm_dir);
		UF_MODL_ask_face_data(EachAd_FaceVector[1]->Tag(), &type1, point1, dir1, box1, &radius1, &rad_data1, &norm_dir1);

		Face*TopFace; Face*BottomFace;
		//判断壁面普通孔  //加上面 的类型圆柱圆锥面，去除两端平面

		if (radius>200 && radius1>200)
		{
			//UF_DISP_set_highlight(EachFace->Tag(),1);
			SealFace_WallNormalHole.push_back(EachFace);
			continue;
		}

		std::vector<Edge*>EachFace_EdgeVector;

			

		Edge*FullCircleEdge;//种子面的完整圆弧边
		EachFace_EdgeVector = EachFace->GetEdges();

		//if (EachFace_EdgeVector.size() != 2) //增大容错
		//{
		//	continue;
		//}


		int FullNum = 0;
		for (std::vector<Edge*>::size_type j = 0; j != EachFace_EdgeVector.size(); j++)
		{
			if (IsCircleEdgeComplete(EachFace_EdgeVector[j]))
			{
				FullNum++;
				FullCircleEdge = EachFace_EdgeVector[j];
			}
		}
		if (FullNum != 1)//这里要求必须是"单侧"完整圆弧
		{
			continue;
		}

		Face *MidPlanar;
		GetOneAdjacentFace(FullCircleEdge, EachFace, MidPlanar);

		if (MidPlanar->SolidFaceType() != Face::FaceTypePlanar)
		{
			continue;
		}

		Face*CircleFace;
		Get_Next_Face(MidPlanar, EachFace, CircleFace);
		if (CircleFace == MidPlanar)
		{
			continue;
		}

		double CircleRad;
		get_face_maxRad(CircleFace, CircleRad);
		if (CircleRad>3)
		{
			continue;
		}
		Face*BigCylinderFace;
		Get_Next_Face(CircleFace, MidPlanar, BigCylinderFace);
		if (BigCylinderFace->SolidFaceType() == Face::FaceTypeCylindrical)
		{
			SealFace_WallCircleCombineHole.push_back(EachFace);
		}
		else if (BigCylinderFace->SolidFaceType() == Face::FaceTypeConical)
		{
			double Rad;
			double Rad1;
			get_face_maxRad(CircleFace, Rad);
			get_face_maxRad(BigCylinderFace, Rad1);
			std::vector<Edge*>Big_EdgeVector;
			Big_EdgeVector = BigCylinderFace->GetEdges();
			if (Rad<3 && Rad1>100)//限制倒圆角面必须曲率小.同时筋顶面曲率一定要大
			{
				SealFace_RibCombineHole.push_back(EachFace);
			}
		}
	}
	RemoveFaceVectorInFaceVector(SealFace_RibCombineHole, AllFaces);
	RemoveFaceVectorInFaceVector(SealFace_WallCircleCombineHole, AllFaces);
	RemoveFaceVectorInFaceVector(SealFace_WallNormalHole, AllFaces);
	for (std::vector<Face*>::size_type i = 0; i != AllFaces.size(); i++)
	{
		LeftSealHole_FaceVector.push_back(AllFaces[i]);
	}

	//MT_delete_progress_bar(&aa);//删除进度条
	//UF_unload_library(library_name);
}

//创建壁面和筋面孔特征
void CreateWallAndRibMillFeature(std::vector<NXOpen::Face*>SealFace_WallNormalHole, std::vector<NXOpen::Face*>SealFace_WallCircleCombineHole,
	std::vector<NXOpen::Face*>SealFace_RibCombineHole,
	std::vector<WallNormalHole*>&Feature_WallNormalHole,
	std::vector<WallCircleCombineHole *>&Feature_WallCircleCombineHole,
	std::vector<RibCombineHole*>&Feature_RibCombineHole)
{
	//===============================DEFINE PROGRESS Begin===================================================================
	//char *library_name = "D:\\ug10\\UGII\\libdisp.dll";
	//typedef void(*create_progress_bar)(int v1, bool v2, long *v3);//定义传参
	//create_progress_bar MT_create_progress_bar = NULL;
	//UF_load_library(library_name, "?MT_create_progress_bar@@YA_NH_NPEAJ@Z", (UF_load_f_p_t *)&MT_create_progress_bar);
	//typedef void(*set_progress_pos)(long *v1, int v2);//定义传参
	//set_progress_pos MT_set_progress_pos = NULL;
	//UF_load_library(library_name, "?MT_set_progress_pos@@YAXPEAJH@Z", (UF_load_f_p_t *)&MT_set_progress_pos);
	//typedef void(*show_progress_bar)(long *v1);//定义传参
	//show_progress_bar MT_show_progress_bar = NULL;
	//UF_load_library(library_name, "?MT_show_progress_bar@@YAXPEAJ@Z", (UF_load_f_p_t *)&MT_show_progress_bar);
	//typedef void(*set_progress_range)(long *v1, int v2, int v3);//定义传参
	//set_progress_range MT_set_progress_range = NULL;
	//UF_load_library(library_name, "?MT_set_progress_range@@YAXPEAJHH@Z", (UF_load_f_p_t *)&MT_set_progress_range);
	//typedef __int64(*ask_progress_cue_context)(void);//定义传参
	//ask_progress_cue_context MT_ask_progress_cue_context = NULL;
	//UF_load_library(library_name, "?MT_ask_progress_cue_context@@YAHXZ", (UF_load_f_p_t *)&MT_ask_progress_cue_context);
	//typedef __int64(*delete_progress_bar)(long *v1);//定义传参
	//delete_progress_bar MT_delete_progress_bar = NULL;
	//UF_load_library(library_name, "?MT_delete_progress_bar@@YAXPEAJ@Z", (UF_load_f_p_t *)&MT_delete_progress_bar);
	//typedef __int64(*set_progress_text)(long *v1, char *v2, bool v3);//定义传参
	//set_progress_text MT_set_progress_text = NULL;
	//UF_load_library(library_name, "?MT_set_progress_text@@YAXPEAJPEAD_N@Z", (UF_load_f_p_t *)&MT_set_progress_text);
	//if (MT_ask_progress_cue_context == NULL || MT_create_progress_bar == NULL || MT_show_progress_bar == NULL
	//	|| MT_set_progress_text == NULL || MT_set_progress_range == NULL || MT_set_progress_pos == NULL
	//	|| MT_delete_progress_bar == NULL)
	//{
	//	uc1601("进度条报错提示", 1);
	//	return;
	//}

	//__int64 cc = MT_ask_progress_cue_context();
	//long aa = 0;
	//MT_create_progress_bar(cc, true, &aa);//true和false控制是否显示百分比数字
	//MT_show_progress_bar(&aa);
	//MT_set_progress_text(&aa, "Loading", true);//此处用中文好像不显示
	//int num0=SealFace_WallNromalHole.size()+SealFace_WallCircleCombineHole.size()+SealFace_RibCombineHole.size();
	//MT_set_progress_range(&aa, 0, num0);
	//int NowNum=0;
	//===============================DEFINE PROGRESS END===================================================================
	for (std::vector<Face*>::size_type i = 0; i != SealFace_WallNormalHole.size(); i++)
	{
		/*MT_set_progress_pos(&aa, NowNum++);*/
		/*UF_UI_set_status("孔特征");*/
		Face *EachFace;
		EachFace = SealFace_WallNormalHole[i];

		std::vector<Face*>EachAd_FaceVector;
		get_Adjacent_Faces(EachFace, EachAd_FaceVector);
		if (EachAd_FaceVector.size() != 2)
		{
			continue;
		}
		int type = 0, type1 = 0;       //判断面类型
		int norm_dir = 0, norm_dir1 = 0;   //-1=外R，0=内R
		double point[3], point1[3];  //轴中心 点
		double dir[3], dir1[3];    //轴方向
		double box[6], box1[6];    //极点坐标
		double radius, radius1;    //半径 圆锥=最小半径 + 最大半径 /2
		double rad_data, rad_data1;

		UF_MODL_ask_face_data(EachAd_FaceVector[0]->Tag(), &type, point, dir, box, &radius, &rad_data, &norm_dir);
		UF_MODL_ask_face_data(EachAd_FaceVector[1]->Tag(), &type1, point1, dir1, box1, &radius1, &rad_data1, &norm_dir1);

		Face *TopFace; Face *BottomFace;
		//判断壁面普通孔  //加上面 的类型圆柱圆锥面，去除两端平面

		if (radius>200 && radius1>200)
		{
			if (radius > radius1)
			{
				TopFace = EachAd_FaceVector[0];
				BottomFace = EachAd_FaceVector[1];
			}
			else
			{
				TopFace = EachAd_FaceVector[1];
				BottomFace = EachAd_FaceVector[0];
			}
		}
		WallNormalHole *Feature = new WallNormalHole;
		Feature->TopFaceVector.push_back(TopFace);
		Feature->InWallVector.push_back(EachFace);
		Feature->BottomFaceVector.push_back(BottomFace);
		Feature_WallNormalHole.push_back(Feature);
	}


	for (std::vector<Face*>::size_type i = 0; i != SealFace_WallCircleCombineHole.size(); i++)
	{
		//MT_set_progress_pos(&aa, NowNum++);
		Face *EachFace;
		Face *TopFace;
		Face *TopInWall;
		Face *Circle;
		Face *Planer;
		Face *BottomFace;
		EachFace = SealFace_WallCircleCombineHole[i];
		std::vector<Edge*>EachFace_EdgeVector;
		EachFace_EdgeVector = EachFace->GetEdges();
		if (EachFace_EdgeVector.size() != 2)//种子面必须时两个边
		{
			continue;
		}

		Edge *RightEdge; Edge *WrongEdge;
		if (IsCircleEdgeComplete(EachFace_EdgeVector[0]))
		{
			RightEdge = EachFace_EdgeVector[0]; WrongEdge = EachFace_EdgeVector[1];
		}
		else if (IsCircleEdgeComplete(EachFace_EdgeVector[1]))
		{
			RightEdge = EachFace_EdgeVector[1]; WrongEdge = EachFace_EdgeVector[0];
		}
		else
		{
			continue;//找到正确的边，否则就不构建特征了
		}

		GetOneAdjacentFace(WrongEdge, EachFace, BottomFace);
		GetOneAdjacentFace(RightEdge, EachFace, Planer);
		Get_Next_Face(Planer, EachFace, Circle);
		if (Circle == Planer) { continue; }
		Get_Next_Face(Circle, Planer, TopInWall);
		if (TopInWall == Circle){ continue; }
		Get_Next_Face(TopInWall, Circle, TopFace);
		if (TopFace == TopInWall){ continue; }

		WallCircleCombineHole *Feature = new WallCircleCombineHole;
		Feature->TopFaceVector.push_back(TopFace);
		Feature->TopInWallVector.push_back(TopInWall);
		Feature->CircleVector.push_back(Circle);
		Feature->PlanerVector.push_back(Planer);
		Feature->BottomInWallVector.push_back(EachFace);
		Feature->BottomFaceVector.push_back(BottomFace);
		Feature_WallCircleCombineHole.push_back(Feature);//test ok
	}

	for (std::vector<Face*>::size_type i = 0; i != SealFace_RibCombineHole.size(); i++)
	{
		//MT_set_progress_pos(&aa, NowNum++);
		Face*EachFace;
		EachFace = SealFace_RibCombineHole[i];
		Face* TopFace;
		Face* Circle;
		Face* Planer;
		Face* Right;
		Face* Right1;
		Face* Right2;
		Face* BottomFace;

		std::vector<Edge*>EachFace_EdgeVector;
		EachFace_EdgeVector = EachFace->GetEdges();
		Edge*RightEdge; std::vector<Edge*>WrongEdgeVector;
		if (EachFace_EdgeVector.size()<2)
		{
			continue;
		}

		for (std::vector<Edge*>::size_type j = 0; j != EachFace_EdgeVector.size(); j++)
		{
			if (IsCircleEdgeComplete(EachFace_EdgeVector[j]))
			{
				//UF_DISP_set_highlight(EachFace_EdgeVector[j]->Tag(),1);
				RightEdge = EachFace_EdgeVector[j];
			}
			else if (IsCircleEdgeComplete(EachFace_EdgeVector[j]) == 0)
			{
				//UF_DISP_set_highlight(EachFace_EdgeVector[j]->Tag(),1);
				WrongEdgeVector.push_back(EachFace_EdgeVector[j]);
			}
		}

		//这里开始往下找
		if (WrongEdgeVector.size() == 1)
		{
			//UF_DISP_set_highlight(WrongEdgeVector[0]->Tag(),1);
			//UF_DISP_set_highlight(EachFace->Tag(),1);
			GetOneAdjacentFace(WrongEdgeVector[0], EachFace, Right);//这里不太懂为什么Right不能使用容器？？？？？？？？
			Get_Next_Face(Right, EachFace, BottomFace);
			if (BottomFace == Right){ continue; }

			//这里继续向上找
			GetOneAdjacentFace(RightEdge, EachFace, Planer);
			Get_Next_Face(Planer, EachFace, Circle);
			if (Circle == Planer){ continue; }
			Get_Next_Face(Circle, Planer, TopFace);
			if (TopFace == Circle){ continue; }

			RibCombineHole *Feature = new RibCombineHole;
			Feature->TopFaceVector.push_back(TopFace);
			Feature->CircleVector.push_back(Circle);
			Feature->PlanerVector.push_back(Planer);
			Feature->InWallVector.push_back(EachFace);
			Feature->RightVector.push_back(Right);
			Feature->BottomFaceVector.push_back(BottomFace);
			Feature_RibCombineHole.push_back(Feature);
		}
		else if (WrongEdgeVector.size() == 2)
		{

			std::vector<Face*>TempFaceVector;
			GetOneAdjacentFace(WrongEdgeVector[0], EachFace, Right1);
			GetOneAdjacentFace(WrongEdgeVector[1], EachFace, Right2);
			get_Adjacent_Faces(Right1, TempFaceVector);
			for (std::vector<Face*>::size_type t = 0; t != TempFaceVector.size(); t++)
			{
				if (TempFaceVector[t] != EachFace&&TempFaceVector[t] != Right2)
				{
					BottomFace = TempFaceVector[t];
				}
			}
			//这里继续向上找
			GetOneAdjacentFace(RightEdge, EachFace, Planer);
			Get_Next_Face(Planer, EachFace, Circle);
			if (Circle == Planer){ continue; }
			Get_Next_Face(Circle, Planer, TopFace);
			if (TopFace == Circle){ continue; }

			RibCombineHole *Feature = new RibCombineHole;
			Feature->TopFaceVector.push_back(TopFace);
			Feature->CircleVector.push_back(Circle);
			Feature->PlanerVector.push_back(Planer);
			Feature->InWallVector.push_back(EachFace);
			Feature->RightVector.push_back(Right1);
			Feature->RightVector.push_back(Right2);
			Feature->BottomFaceVector.push_back(BottomFace);
			Feature_RibCombineHole.push_back(Feature);
		}
	}
	//MT_delete_progress_bar(&aa);//删除进度条
	//UF_unload_library(library_name);

}

//凸台非复合孔的识别
void BossHoleRecognition1(std::vector<Face*>AllFaces, std::vector<Face*>&LeftSealHole_FaceVector,
	std::vector<NXOpen::Face*>&SealFace_BossNormalHole,//凸台通孔
	std::vector<NXOpen::Face*>&SealFace_BossOneRightHole,//凸台单侧直角通孔
	std::vector<NXOpen::Face*>&SealFace_BossOneCircleHole,//凸台单侧圆角通孔
	std::vector<NXOpen::Face*>&SealFace_BossDoubleRightHole,//凸台双侧直角通孔
	std::vector<NXOpen::Face*>&SealFace_BossDoubleCircleHole,//凸台双侧圆角通孔
	std::vector<NXOpen::Face*>&SealFace_BossOneRightOneCircleHole,//凸台单侧直角单侧圆角通孔)
	std::vector<NXOpen::Face*>&SealFace_BossNormalBlindHole,//凸台无倒角盲孔
	std::vector<NXOpen::Face*>&SealFace_BossRightBlindHole)//凸台倒斜角盲孔)
{
	//===============================DEFINE PROGRESS Begin===================================================================
	//char *library_name = "D:\\ug10\\UGII\\libdisp.dll";
	//typedef void(*create_progress_bar)(int v1, bool v2, long *v3);//定义传参
	//create_progress_bar MT_create_progress_bar = NULL;
	//UF_load_library(library_name, "?MT_create_progress_bar@@YA_NH_NPEAJ@Z", (UF_load_f_p_t *)&MT_create_progress_bar);
	//typedef void(*set_progress_pos)(long *v1, int v2);//定义传参
	//set_progress_pos MT_set_progress_pos = NULL;
	//UF_load_library(library_name, "?MT_set_progress_pos@@YAXPEAJH@Z", (UF_load_f_p_t *)&MT_set_progress_pos);
	//typedef void(*show_progress_bar)(long *v1);//定义传参
	//show_progress_bar MT_show_progress_bar = NULL;
	//UF_load_library(library_name, "?MT_show_progress_bar@@YAXPEAJ@Z", (UF_load_f_p_t *)&MT_show_progress_bar);
	//typedef void(*set_progress_range)(long *v1, int v2, int v3);//定义传参
	//set_progress_range MT_set_progress_range = NULL;
	//UF_load_library(library_name, "?MT_set_progress_range@@YAXPEAJHH@Z", (UF_load_f_p_t *)&MT_set_progress_range);
	//typedef __int64(*ask_progress_cue_context)(void);//定义传参
	//ask_progress_cue_context MT_ask_progress_cue_context = NULL;
	//UF_load_library(library_name, "?MT_ask_progress_cue_context@@YAHXZ", (UF_load_f_p_t *)&MT_ask_progress_cue_context);
	//typedef __int64(*delete_progress_bar)(long *v1);//定义传参
	//delete_progress_bar MT_delete_progress_bar = NULL;
	//UF_load_library(library_name, "?MT_delete_progress_bar@@YAXPEAJ@Z", (UF_load_f_p_t *)&MT_delete_progress_bar);
	//typedef __int64(*set_progress_text)(long *v1, char *v2, bool v3);//定义传参
	//set_progress_text MT_set_progress_text = NULL;
	//UF_load_library(library_name, "?MT_set_progress_text@@YAXPEAJPEAD_N@Z", (UF_load_f_p_t *)&MT_set_progress_text);
	//if (MT_ask_progress_cue_context == NULL || MT_create_progress_bar == NULL || MT_show_progress_bar == NULL
	//	|| MT_set_progress_text == NULL || MT_set_progress_range == NULL || MT_set_progress_pos == NULL
	//	|| MT_delete_progress_bar == NULL)
	//{
	//	uc1601("进度条报错提示", 1);
	//	return;
	//}

	//__int64 cc = MT_ask_progress_cue_context();
	//long aa = 0;
	//MT_create_progress_bar(cc, true, &aa);//true和false控制是否显示百分比数字
	//MT_show_progress_bar(&aa);
	//MT_set_progress_text(&aa, "Loading", true);//此处用中文好像不显示

	//int num0= AllFaces.size();
	//MT_set_progress_range(&aa, 0, num0);
	//int NowNum=0;
	//===============================DEFINE PROGRESS END===================================================================
	for (std::vector<Face*>::size_type i = 0; i != AllFaces.size(); i++)
	{
		/*MT_set_progress_pos(&aa, NowNum++);*/
		/*UF_UI_set_status("凸台单侧孔特征识别");*/
		Face*EachFace;
		EachFace = AllFaces[i];

		std::vector<Edge*>EachFace_EdgeVector;
		EachFace_EdgeVector = EachFace->GetEdges();
		if (EachFace_EdgeVector.size() != 2)
		{
			/*LeftSealHole_FaceVector.push_back(EachFace);*/
			continue;
		}//凸台孔种子面的边必须是两个
		
		/*UF_OBJ_set_color(EachFace->Tag(), 50);*/


		Edge*RightEdge; Edge*WrongEdge;
		//这里是找寻外侧和内侧边   直角边有整圆，圆角边没有
		if (IsCircleEdgeComplete(EachFace_EdgeVector[0]) == 0 && IsCircleEdgeComplete(EachFace_EdgeVector[1]) == 0)//两侧均为不完整圆弧
		{
			/*UF_OBJ_set_color(EachFace->Tag(), 30);*/
			continue;
		}

		

		else if (IsCircleEdgeComplete(EachFace_EdgeVector[0]) && IsCircleEdgeComplete(EachFace_EdgeVector[1]))//两侧均为完整圆弧
		{
			

			//双侧直角，边中心点与坐标原点距离找寻外侧和内侧边 
			double point[3]; point[0] = 0.0; point[1] = 0.0; point[2] = 0.0;
			UF_EVAL_arc_t arc_1;
			UF_EVAL_arc_t arc_2;//定义圆
			UF_EVAL_p_t evaluator_1 = NULL;
			UF_EVAL_p_t evaluator_2 = NULL;
			double distance1 = 0; double distance2 = 0;
			UF_EVAL_initialize(EachFace_EdgeVector[0]->Tag(), &evaluator_1);
			UF_EVAL_initialize(EachFace_EdgeVector[1]->Tag(), &evaluator_2);
			UF_EVAL_ask_arc(evaluator_1, &arc_1);
			UF_EVAL_ask_arc(evaluator_2, &arc_2);
			UF_VEC3_distance(arc_1.center, point, &distance1);//把两个点的连线距离赋值到cydistance1里面
			UF_VEC3_distance(arc_2.center, point, &distance2);
			if (distance1>distance2)
			{
				RightEdge = EachFace_EdgeVector[0];
				WrongEdge = EachFace_EdgeVector[1];
			}
			else
			{
				RightEdge = EachFace_EdgeVector[1];
				WrongEdge = EachFace_EdgeVector[0];
			}
		}
		else  if (IsCircleEdgeComplete(EachFace_EdgeVector[0]) == 0 && IsCircleEdgeComplete(EachFace_EdgeVector[1]) == 1)//单侧完整圆弧
		{
			/*UF_OBJ_set_color(EachFace->Tag(), 70);*/
			RightEdge = EachFace_EdgeVector[1];
			WrongEdge = EachFace_EdgeVector[0];
		}
		else  if (IsCircleEdgeComplete(EachFace_EdgeVector[0]) == 1 && IsCircleEdgeComplete(EachFace_EdgeVector[1]) == 0)//单侧完整圆弧
		{
			/*UF_OBJ_set_color(EachFace->Tag(), 70);*/
			RightEdge = EachFace_EdgeVector[0];
			WrongEdge = EachFace_EdgeVector[1];
		}

		Face *InsideFace; Face *OutsideFace;//种子面的内外邻面
		GetOneAdjacentFace(WrongEdge, EachFace, InsideFace);
		GetOneAdjacentFace(RightEdge, EachFace, OutsideFace);

		if (OutsideFace->SolidFaceType() == Face::FaceTypeConical)
		{
			if (InsideFace->SolidFaceType() == Face::FaceTypePlanar)
			{
				SealFace_BossOneRightHole.push_back(EachFace);//凸台单侧直角通孔
			}
			else if (InsideFace->SolidFaceType() == Face::FaceTypeConical || InsideFace->SolidFaceType() == Face::FaceTypeCylindrical ||
				InsideFace->SolidFaceType() == Face::FaceTypeSurfaceOfRevolution ||
				InsideFace->SolidFaceType() == Face::FaceTypeParametric || InsideFace->SolidFaceType() == Face::FaceTypeBlending)
			{
				double Rad;
				get_face_maxRad(InsideFace, Rad);
				if (Rad>100)
				{
					SealFace_BossOneRightHole.push_back(EachFace);//凸台单侧直角通孔
				}
				else
				{
					if (InsideFace->SolidFaceType() == Face::FaceTypeConical)
					{
						std::vector<Edge*> BlindConcialEdge;
						BlindConcialEdge.clear();
						BlindConcialEdge = InsideFace->GetEdges();
						if (BlindConcialEdge.size() == 1)
						{
							SealFace_BossRightBlindHole.push_back(EachFace);//凸台倒斜角盲孔)
						}
						else
						{
							SealFace_BossDoubleRightHole.push_back(EachFace);//凸台双侧直角通孔
						}
					}
					else if (InsideFace->SolidFaceType() == Face::FaceTypeParametric)
					{
						SealFace_BossDoubleRightHole.push_back(EachFace);//凸台双侧直角通孔
					}
					else if (InsideFace->SolidFaceType() == Face::FaceTypeBlending)
					{
						SealFace_BossOneRightOneCircleHole.push_back(EachFace);//凸台单侧直角单侧圆角通孔)
					}
				}
			}
		}

		else if (OutsideFace->SolidFaceType() == Face::FaceTypeSurfaceOfRevolution)
		{
			if (InsideFace->SolidFaceType() == Face::FaceTypeSurfaceOfRevolution ||
				InsideFace->SolidFaceType() == Face::FaceTypeBlending)
			{
				SealFace_BossDoubleCircleHole.push_back(EachFace);//凸台双侧圆角通孔
			}
			else if (InsideFace->SolidFaceType() == Face::FaceTypeConical ||
				InsideFace->SolidFaceType() == Face::FaceTypeCylindrical)
			{//圆锥可能是直角面，构成单侧直角单侧圆角
				double rad;
				get_face_maxRad(InsideFace, rad);

				if (rad <100)
				{
					SealFace_BossOneRightOneCircleHole.push_back(EachFace);//凸台单侧直角单侧圆角通孔
				}
			}
		}
		else if (OutsideFace->SolidFaceType() == Face::FaceTypePlanar)
		{
			Face*TempFace;
			Get_Next_Face(OutsideFace, EachFace, TempFace);
			if (TempFace != OutsideFace)
			{
				int type = 0;       //判断面类型
				int norm_dir = 0;   //-1=外R，0=内R
				double point[3];  //轴中心 点
				double dir[3];    //轴方向
				double box[6];    //极点坐标
				double radius;    //半径 圆锥=最小半径 + 最大半径 /2
				double rad_data;

				UF_MODL_ask_face_data(TempFace->Tag(), &type, point, dir, box, &radius, &rad_data, &norm_dir);

				if (type == 16 && norm_dir == -1)
				{
					continue;
				}//排除复合无圆角孔
				if (type == 19)
				{
					continue;//多层孔
				}
			}
			if (InsideFace->SolidFaceType() == Face::FaceTypePlanar)
			{

				std::vector<Edge*> PlannerFaceEdge;
				PlannerFaceEdge.clear();
				PlannerFaceEdge = InsideFace->GetEdges();
				if (PlannerFaceEdge.size() < 3)//排除外宽内窄孔上顶面
				{
					continue;
				}//排除复合无圆角孔

				SealFace_BossNormalHole.push_back(EachFace);

			}

			else if (InsideFace->SolidFaceType() == Face::FaceTypeCylindrical ||
				InsideFace->SolidFaceType() == Face::FaceTypeConical)
			{

				std::vector<Edge*> ConcialFaceEdge;
				ConcialFaceEdge = InsideFace->GetEdges();
				if (ConcialFaceEdge.size() == 2)
				{
					continue;
				}

				else if (ConcialFaceEdge.size() == 1)//有可能外平面内侧倒直角，现在还没有
				{
					SealFace_BossNormalBlindHole.push_back(EachFace);
				}
				else
				{
					SealFace_BossNormalHole.push_back(EachFace);
				}

			}
		}

	}

	RemoveFaceVectorInFaceVector(SealFace_BossNormalHole, AllFaces);
	RemoveFaceVectorInFaceVector(SealFace_BossOneRightHole, AllFaces);
	RemoveFaceVectorInFaceVector(SealFace_BossOneCircleHole, AllFaces);
	RemoveFaceVectorInFaceVector(SealFace_BossOneRightOneCircleHole, AllFaces);
	RemoveFaceVectorInFaceVector(SealFace_BossDoubleRightHole, AllFaces);
	RemoveFaceVectorInFaceVector(SealFace_BossDoubleCircleHole, AllFaces);
	RemoveFaceVectorInFaceVector(SealFace_BossNormalBlindHole, AllFaces);
	RemoveFaceVectorInFaceVector(SealFace_BossRightBlindHole, AllFaces);

	for (std::vector<Face*>::size_type i = 0; i != AllFaces.size(); i++)
	{
		LeftSealHole_FaceVector.push_back(AllFaces[i]);
	}

	//MT_delete_progress_bar(&aa);//删除进度条
	//UF_unload_library(library_name);
}



//---------------------------------31矩形普通凸台识别---------------------------------
void RectangleNormalBossRecognition_31(
    const std::vector<NXOpen::Face*>& BossCandidatePlanerFaces_31,
    std::vector<RectangleNormalBoss_31*>& TempRectBoss_31)
{
    for (std::vector<NXOpen::Face*>::size_type i_31 = 0; i_31 != BossCandidatePlanerFaces_31.size(); i_31++)
    {
        NXOpen::Face* SeedFace_31 = BossCandidatePlanerFaces_31[i_31];
        if (SeedFace_31->SolidFaceType() != NXOpen::Face::FaceTypePlanar)
        {
            continue;
        }

        std::vector<NXOpen::Face*> AdjacentFaces_31;
        get_External_Adjacent_Faces(SeedFace_31, AdjacentFaces_31);
        RemoveDplicateFace(AdjacentFaces_31);

        if (AdjacentFaces_31.size() != 4)
        {
            continue;
        }

        bool AllPlanar_31 = true;
        for (std::vector<NXOpen::Face*>::size_type j_31 = 0; j_31 != AdjacentFaces_31.size(); j_31++)
        {
            if (AdjacentFaces_31[j_31]->SolidFaceType() != NXOpen::Face::FaceTypePlanar)
            {
                AllPlanar_31 = false;
                break;
            }
        }

        if (AllPlanar_31)
        {
            // 31新增：四个邻面相互平行或垂直，并且两组平行对面的边数分别相等
            std::vector<NXOpen::Vector3d> AdjacentNormals_31;
            for (std::vector<NXOpen::Face*>::size_type j_31 = 0; j_31 != AdjacentFaces_31.size(); j_31++)
            {
                NXOpen::Vector3d Normal_31;
                get_MainNormal_fr_plane(AdjacentFaces_31[j_31], Normal_31);
                AdjacentNormals_31.push_back(Normal_31);
            }

            const double AngleTolerance_31 = 2.0;
            bool RectangularLayout_31 = true;
            int ParallelFacePairNum_31 = 0;
            for (int FaceIndexA_31 = 0; FaceIndexA_31 < 4 && RectangularLayout_31; FaceIndexA_31++)
            {
                for (int FaceIndexB_31 = FaceIndexA_31 + 1; FaceIndexB_31 < 4; FaceIndexB_31++)
                {
                    NXOpen::Vector3d NormalA_31 = AdjacentNormals_31[FaceIndexA_31];
                    NXOpen::Vector3d NormalB_31 = AdjacentNormals_31[FaceIndexB_31];
                    double NormalALength_31 = sqrt(NormalA_31.X * NormalA_31.X + NormalA_31.Y * NormalA_31.Y + NormalA_31.Z * NormalA_31.Z);
                    double NormalBLength_31 = sqrt(NormalB_31.X * NormalB_31.X + NormalB_31.Y * NormalB_31.Y + NormalB_31.Z * NormalB_31.Z);
                    if (NormalALength_31 < 0.000000001 || NormalBLength_31 < 0.000000001)
                    {
                        RectangularLayout_31 = false;
                        break;
                    }
                    double CosAngle_31 = (NormalA_31.X * NormalB_31.X + NormalA_31.Y * NormalB_31.Y + NormalA_31.Z * NormalB_31.Z) /
                        (NormalALength_31 * NormalBLength_31);
                    if (CosAngle_31 > 1.0) CosAngle_31 = 1.0;
                    if (CosAngle_31 < -1.0) CosAngle_31 = -1.0;
                    double Angle_31 = acos(CosAngle_31) * 180.0 / PI;
                    bool IsParallel_31 = (std::abs(Angle_31) < AngleTolerance_31 || std::abs(Angle_31 - 180.0) < AngleTolerance_31);
                    bool IsVertical_31 = (std::abs(Angle_31 - 90.0) < AngleTolerance_31);
                    if (!IsParallel_31 && !IsVertical_31)
                    {
                        RectangularLayout_31 = false;
                        break;
                    }
                    if (IsParallel_31)
                    {
                        ParallelFacePairNum_31++;
                        std::vector<NXOpen::Edge*> EdgeVectorA_31 = AdjacentFaces_31[FaceIndexA_31]->GetEdges();
                        std::vector<NXOpen::Edge*> EdgeVectorB_31 = AdjacentFaces_31[FaceIndexB_31]->GetEdges();
                        if (EdgeVectorA_31.size() != EdgeVectorB_31.size())
                        {
                            RectangularLayout_31 = false;
                            break;
                        }
                    }
                }
            }

            if (ParallelFacePairNum_31 != 2)
            {
                RectangularLayout_31 = false;
            }

            if (RectangularLayout_31)
            {
                RectangleNormalBoss_31* Feature_31 = new RectangleNormalBoss_31;
                Feature_31->TopFaceVector.push_back(SeedFace_31);
                for (std::vector<NXOpen::Face*>::size_type j_31 = 0; j_31 != AdjacentFaces_31.size(); j_31++)
                {
                    Feature_31->SideFaceVector.push_back(AdjacentFaces_31[j_31]);
                }
                TempRectBoss_31.push_back(Feature_31);
            }
        }
    }
}


void CreateRectangleNormalBossFeature_31(
    std::vector<RectangleNormalBoss_31*>& TempRectBoss_31,
    std::vector<RectangleNormalBoss_31*>& Feature_RectangleNormalBoss_31)
{
    for (std::vector<RectangleNormalBoss_31*>::size_type i = 0; i != TempRectBoss_31.size(); i++)
    {
        Feature_RectangleNormalBoss_31.push_back(TempRectBoss_31[i]);
    }
}


//---------------------------------31矩形倒圆角阶梯凸台识别---------------------------------
void RectangleCircleDoubleLayerBossRecognition_31(
    const std::vector<NXOpen::Face*>& BossCandidatePlanerFaces_31,
    std::vector<RectangleCircleDoubleLayerBoss_31*>& TempRectangleCircleDoubleLayerBoss_31)
{
    for (std::vector<NXOpen::Face*>::size_type i_31 = 0; i_31 != BossCandidatePlanerFaces_31.size(); i_31++)
    {
        NXOpen::Face* SeedFace_31 = BossCandidatePlanerFaces_31[i_31];
        if (SeedFace_31->SolidFaceType() != NXOpen::Face::FaceTypePlanar)
        {
            continue;
        }

        std::vector<NXOpen::Face*> SideFaceVector_31;
        get_External_Adjacent_Faces(SeedFace_31, SideFaceVector_31);
        RemoveDplicateFace(SideFaceVector_31);
        if (SideFaceVector_31.size() != 8)
        {
            continue;
        }

        bool AllSideFacesAreSwept_31 = true;
        for (std::vector<NXOpen::Face*>::size_type j_31 = 0; j_31 != SideFaceVector_31.size(); j_31++)
        {
            if (SideFaceVector_31[j_31]->SolidFaceType() != NXOpen::Face::FaceTypeSwept)
            {
                AllSideFacesAreSwept_31 = false;
                break;
            }
        }
        if (!AllSideFacesAreSwept_31)
        {
            continue;
        }

        //从第一个侧壁扫掠面的相邻平面中寻找8个侧壁共同相邻的唯一底面。
        std::vector<NXOpen::Face*> FirstSideAdjacentFaceVector_31;
        get_Adjacent_Faces(SideFaceVector_31[0], FirstSideAdjacentFaceVector_31);
        RemoveDplicateFace(FirstSideAdjacentFaceVector_31);
        std::vector<NXOpen::Face*> BottomFaceCandidateVector_31;
        for (std::vector<NXOpen::Face*>::size_type j_31 = 0;
            j_31 != FirstSideAdjacentFaceVector_31.size(); j_31++)
        {
            NXOpen::Face* BottomFaceCandidate_31 = FirstSideAdjacentFaceVector_31[j_31];
            if (BottomFaceCandidate_31->Tag() == SeedFace_31->Tag() ||
                BottomFaceCandidate_31->SolidFaceType() != NXOpen::Face::FaceTypePlanar)
            {
                continue;
            }

            bool IsCommonBottomFace_31 = true;
            for (std::vector<NXOpen::Face*>::size_type k_31 = 1; k_31 != SideFaceVector_31.size(); k_31++)
            {
                std::vector<NXOpen::Face*> EachSideAdjacentFaceVector_31;
                get_Adjacent_Faces(SideFaceVector_31[k_31], EachSideAdjacentFaceVector_31);
                RemoveDplicateFace(EachSideAdjacentFaceVector_31);
                if (Is_Face_in_lpFace(BottomFaceCandidate_31, EachSideAdjacentFaceVector_31) == -1)
                {
                    IsCommonBottomFace_31 = false;
                    break;
                }
            }
            if (IsCommonBottomFace_31)
            {
                BottomFaceCandidateVector_31.push_back(BottomFaceCandidate_31);
            }
        }
        RemoveDplicateFace(BottomFaceCandidateVector_31);
        if (BottomFaceCandidateVector_31.size() != 1)
        {
            continue;
        }

        NXOpen::Face* BottomFace_31 = BottomFaceCandidateVector_31[0];
        bool FeatureAlreadyExists_31 = false;
        for (std::vector<RectangleCircleDoubleLayerBoss_31*>::size_type j_31 = 0;
            j_31 != TempRectangleCircleDoubleLayerBoss_31.size(); j_31++)
        {
            RectangleCircleDoubleLayerBoss_31* ExistingFeature_31 =
                TempRectangleCircleDoubleLayerBoss_31[j_31];
            if (ExistingFeature_31->TopFaceVector.size() != 1 ||
                ExistingFeature_31->BottomFaceVector.size() != 1 ||
                ExistingFeature_31->SideFaceVector.size() != SideFaceVector_31.size())
            {
                continue;
            }

            NXOpen::Face* ExistingTopFace_31 = ExistingFeature_31->TopFaceVector[0];
            NXOpen::Face* ExistingBottomFace_31 = ExistingFeature_31->BottomFaceVector[0];
            bool SameTopAndBottomPair_31 =
                (ExistingTopFace_31->Tag() == SeedFace_31->Tag() &&
                    ExistingBottomFace_31->Tag() == BottomFace_31->Tag()) ||
                (ExistingTopFace_31->Tag() == BottomFace_31->Tag() &&
                    ExistingBottomFace_31->Tag() == SeedFace_31->Tag());
            if (!SameTopAndBottomPair_31)
            {
                continue;
            }

            bool SameSideFaceSet_31 = true;
            for (std::vector<NXOpen::Face*>::size_type k_31 = 0;
                k_31 != SideFaceVector_31.size(); k_31++)
            {
                if (Is_Face_in_lpFace(SideFaceVector_31[k_31], ExistingFeature_31->SideFaceVector) == -1)
                {
                    SameSideFaceSet_31 = false;
                    break;
                }
            }
            if (SameSideFaceSet_31)
            {
                FeatureAlreadyExists_31 = true;
                break;
            }
        }
        if (FeatureAlreadyExists_31)
        {
            continue;
        }

        RectangleCircleDoubleLayerBoss_31* Feature_31 = new RectangleCircleDoubleLayerBoss_31;
        Feature_31->TopFaceVector.push_back(SeedFace_31);
        PutFaceVectorIntoFaceVector(SideFaceVector_31, Feature_31->SideFaceVector);
        Feature_31->BottomFaceVector.push_back(BottomFace_31);
        TempRectangleCircleDoubleLayerBoss_31.push_back(Feature_31);
    }
}


void CreateRectangleCircleDoubleLayerBossFeature_31(
    std::vector<RectangleCircleDoubleLayerBoss_31*>& TempRectangleCircleDoubleLayerBoss_31,
    std::vector<RectangleCircleDoubleLayerBoss_31*>& Feature_RectangleCircleDoubleLayerBoss_31)
{
    for (std::vector<RectangleCircleDoubleLayerBoss_31*>::size_type i_31 = 0;
        i_31 != TempRectangleCircleDoubleLayerBoss_31.size(); i_31++)
    {
        Feature_RectangleCircleDoubleLayerBoss_31.push_back(TempRectangleCircleDoubleLayerBoss_31[i_31]);
    }
}





//---------------------------------31吊挂凸台识别---------------------------------
void HangingBossRecognition_31(
    const std::vector<NXOpen::Face*>& BossCandidatePlanerFaces_31,
    std::vector<HangingBoss_31*>& TempHangingBoss_31)
{
    for (std::vector<NXOpen::Face*>::size_type i_31 = 0;
        i_31 != BossCandidatePlanerFaces_31.size(); i_31++)
    {
        NXOpen::Face* TopFace_31 = BossCandidatePlanerFaces_31[i_31];
        if (TopFace_31->SolidFaceType() != NXOpen::Face::FaceTypePlanar)
        {
            continue;
        }

        //顶面外环必须只与一个圆锥倒角面相邻。
        std::vector<NXOpen::Face*> TopExternalAdjacentFaceVector_31;
        get_External_Adjacent_Faces(TopFace_31, TopExternalAdjacentFaceVector_31);
        RemoveDplicateFace(TopExternalAdjacentFaceVector_31);
        if (TopExternalAdjacentFaceVector_31.size() != 1 ||
            TopExternalAdjacentFaceVector_31[0]->SolidFaceType() != NXOpen::Face::FaceTypeConical)
        {
            continue;
        }
        NXOpen::Face* RightFace_31 = TopExternalAdjacentFaceVector_31[0];

        //圆锥倒角面必须只连接一个外圆柱面。
        std::vector<NXOpen::Face*> RightAdjacentFaceVector_31;
        get_Adjacent_Faces(RightFace_31, RightAdjacentFaceVector_31);
        RemoveDplicateFace(RightAdjacentFaceVector_31);
        std::vector<NXOpen::Face*> OuterCylinderFaceVector_31;
        for (std::vector<NXOpen::Face*>::size_type j_31 = 0;
            j_31 != RightAdjacentFaceVector_31.size(); j_31++)
        {
            NXOpen::Face* CandidateCylinderFace_31 = RightAdjacentFaceVector_31[j_31];
            if (CandidateCylinderFace_31->SolidFaceType() != NXOpen::Face::FaceTypeCylindrical)
            {
                continue;
            }

            int CylinderType_31 = 0;
            int CylinderNormalDirection_31 = 0;
            double CylinderPoint_31[3], CylinderDirection_31[3], CylinderBox_31[6];
            double CylinderRadius_31 = 0.0, CylinderRadiusData_31 = 0.0;
            if (UF_MODL_ask_face_data(CandidateCylinderFace_31->Tag(), &CylinderType_31,
                CylinderPoint_31, CylinderDirection_31, CylinderBox_31, &CylinderRadius_31,
                &CylinderRadiusData_31, &CylinderNormalDirection_31) == 0 &&
                CylinderNormalDirection_31 == 1)
            {
                OuterCylinderFaceVector_31.push_back(CandidateCylinderFace_31);
            }
        }
        RemoveDplicateFace(OuterCylinderFaceVector_31);
        if (OuterCylinderFaceVector_31.size() != 1)
        {
            continue;
        }
        NXOpen::Face* SideCylinderFace_31 = OuterCylinderFaceVector_31[0];

        //外圆柱面必须只连接一个平面，该平面作为中间平面。
        std::vector<NXOpen::Face*> CylinderAdjacentFaceVector_31;
        get_Adjacent_Faces(SideCylinderFace_31, CylinderAdjacentFaceVector_31);
        RemoveDplicateFace(CylinderAdjacentFaceVector_31);
        std::vector<NXOpen::Face*> MiddlePlanerFaceCandidateVector_31;
        for (std::vector<NXOpen::Face*>::size_type j_31 = 0;
            j_31 != CylinderAdjacentFaceVector_31.size(); j_31++)
        {
            if (CylinderAdjacentFaceVector_31[j_31]->SolidFaceType() == NXOpen::Face::FaceTypePlanar)
            {
                MiddlePlanerFaceCandidateVector_31.push_back(CylinderAdjacentFaceVector_31[j_31]);
            }
        }
        RemoveDplicateFace(MiddlePlanerFaceCandidateVector_31);
        if (MiddlePlanerFaceCandidateVector_31.size() != 1)
        {
            continue;
        }
        NXOpen::Face* MiddlePlanerFace_31 = MiddlePlanerFaceCandidateVector_31[0];

        //中间平面的外环必须恰好连接6个侧壁平面。
        std::vector<NXOpen::Face*> SideFaceVector_31;
        get_External_Adjacent_Faces(MiddlePlanerFace_31, SideFaceVector_31);
        RemoveDplicateFace(SideFaceVector_31);
        if (SideFaceVector_31.size() != 6)
        {
            continue;
        }
        bool AllSideFacesArePlaner_31 = true;
        for (std::vector<NXOpen::Face*>::size_type j_31 = 0;
            j_31 != SideFaceVector_31.size(); j_31++)
        {
            if (SideFaceVector_31[j_31]->SolidFaceType() != NXOpen::Face::FaceTypePlanar)
            {
                AllSideFacesArePlaner_31 = false;
                break;
            }
        }
        if (!AllSideFacesArePlaner_31)
        {
            continue;
        }

        //从第一个侧壁平面的相邻面中寻找6个侧壁共同相邻的唯一底面。
        std::vector<NXOpen::Face*> FirstSideAdjacentFaceVector_31;
        get_Adjacent_Faces(SideFaceVector_31[0], FirstSideAdjacentFaceVector_31);
        RemoveDplicateFace(FirstSideAdjacentFaceVector_31);
        std::vector<NXOpen::Face*> BottomFaceCandidateVector_31;
        for (std::vector<NXOpen::Face*>::size_type j_31 = 0;
            j_31 != FirstSideAdjacentFaceVector_31.size(); j_31++)
        {
            NXOpen::Face* BottomFaceCandidate_31 = FirstSideAdjacentFaceVector_31[j_31];
            if (BottomFaceCandidate_31->Tag() == MiddlePlanerFace_31->Tag() ||
                BottomFaceCandidate_31->Tag() == TopFace_31->Tag() ||
                BottomFaceCandidate_31->SolidFaceType() != NXOpen::Face::FaceTypePlanar)
            {
                continue;
            }

            bool IsCommonBottomFace_31 = true;
            for (std::vector<NXOpen::Face*>::size_type k_31 = 1;
                k_31 != SideFaceVector_31.size(); k_31++)
            {
                std::vector<NXOpen::Face*> EachSideAdjacentFaceVector_31;
                get_Adjacent_Faces(SideFaceVector_31[k_31], EachSideAdjacentFaceVector_31);
                RemoveDplicateFace(EachSideAdjacentFaceVector_31);
                if (Is_Face_in_lpFace(BottomFaceCandidate_31, EachSideAdjacentFaceVector_31) == -1)
                {
                    IsCommonBottomFace_31 = false;
                    break;
                }
            }
            if (IsCommonBottomFace_31)
            {
                BottomFaceCandidateVector_31.push_back(BottomFaceCandidate_31);
            }
        }
        RemoveDplicateFace(BottomFaceCandidateVector_31);
        if (BottomFaceCandidateVector_31.size() != 1)
        {
            continue;
        }

        bool FeatureAlreadyExists_31 = false;
        for (std::vector<HangingBoss_31*>::size_type j_31 = 0;
            j_31 != TempHangingBoss_31.size(); j_31++)
        {
            if (TempHangingBoss_31[j_31]->TopFaceVector.size() == 1 &&
                TempHangingBoss_31[j_31]->TopFaceVector[0]->Tag() == TopFace_31->Tag())
            {
                FeatureAlreadyExists_31 = true;
                break;
            }
        }
        if (FeatureAlreadyExists_31)
        {
            continue;
        }

        HangingBoss_31* Feature_31 = new HangingBoss_31;
        Feature_31->TopFaceVector.push_back(TopFace_31);
        Feature_31->RightFaceVector.push_back(RightFace_31);
        Feature_31->SideCylinderFaceVector.push_back(SideCylinderFace_31);
        Feature_31->MiddlePlanerFaceVector.push_back(MiddlePlanerFace_31);
        PutFaceVectorIntoFaceVector(SideFaceVector_31, Feature_31->SideFaceVector);
        Feature_31->BottomFaceVector.push_back(BottomFaceCandidateVector_31[0]);
        TempHangingBoss_31.push_back(Feature_31);
    }
}


void CreateHangingBossFeature_31(
    std::vector<HangingBoss_31*>& TempHangingBoss_31,
    std::vector<HangingBoss_31*>& Feature_HangingBoss_31)
{
    for (std::vector<HangingBoss_31*>::size_type i_31 = 0;
        i_31 != TempHangingBoss_31.size(); i_31++)
    {
        Feature_HangingBoss_31.push_back(TempHangingBoss_31[i_31]);
    }
}


//---------------------------------31普通环形下陷识别---------------------------------
void NormalAnnularSubsidenceRecognition_31(
    const std::vector<NXOpen::Face*>& CandidateBottomFaces_31,
    std::vector<std::vector<NXOpen::Face*> >& SealFace_NormalAnnularSubsidence_31)
{
    for (std::vector<NXOpen::Face*>::size_type i_31 = 0;
        i_31 != CandidateBottomFaces_31.size(); i_31++)
    {
        NXOpen::Face* BottomFace_31 = CandidateBottomFaces_31[i_31];
        if (BottomFace_31->SolidFaceType() != NXOpen::Face::FaceTypePlanar)
        {
            continue;
        }

        //下陷底面必须恰好与一个完整内圆柱面和一个完整外圆柱面相邻。
        std::vector<NXOpen::Face*> BottomAdjacentFaceVector_31;
        get_Adjacent_Faces(BottomFace_31, BottomAdjacentFaceVector_31);
        RemoveDplicateFace(BottomAdjacentFaceVector_31);
        if (BottomAdjacentFaceVector_31.size() != 2)
        {
            continue;
        }

        NXOpen::Face* InnerCylinderFace_31 = NULL;
        NXOpen::Face* OuterCylinderFace_31 = NULL;
        double InnerCylinderDirection_31[3] = { 0.0, 0.0, 0.0 };
        double OuterCylinderDirection_31[3] = { 0.0, 0.0, 0.0 };
        double InnerCylinderRadius_31 = 0.0;
        double OuterCylinderRadius_31 = 0.0;
        bool CylinderDataValid_31 = true;

        for (std::vector<NXOpen::Face*>::size_type j_31 = 0;
            j_31 != BottomAdjacentFaceVector_31.size(); j_31++)
        {
            NXOpen::Face* CylinderFace_31 = BottomAdjacentFaceVector_31[j_31];
            if (CylinderFace_31->SolidFaceType() != NXOpen::Face::FaceTypeCylindrical ||
                Get_FullCircle_Num1(CylinderFace_31) < 2)
            {
                CylinderDataValid_31 = false;
                break;
            }

            int CylinderType_31 = 0, CylinderNormalDirection_31 = 0;
            double CylinderPoint_31[3], CylinderDirection_31[3], CylinderBox_31[6];
            double CylinderRadius_31 = 0.0, CylinderRadiusData_31 = 0.0;
            if (UF_MODL_ask_face_data(CylinderFace_31->Tag(), &CylinderType_31,
                CylinderPoint_31, CylinderDirection_31, CylinderBox_31,
                &CylinderRadius_31, &CylinderRadiusData_31, &CylinderNormalDirection_31) != 0)
            {
                CylinderDataValid_31 = false;
                break;
            }

            if (CylinderNormalDirection_31 == -1 && InnerCylinderFace_31 == NULL)
            {
                InnerCylinderFace_31 = CylinderFace_31;
                InnerCylinderRadius_31 = CylinderRadius_31;
                InnerCylinderDirection_31[0] = CylinderDirection_31[0];
                InnerCylinderDirection_31[1] = CylinderDirection_31[1];
                InnerCylinderDirection_31[2] = CylinderDirection_31[2];
            }
            else if (CylinderNormalDirection_31 == 1 && OuterCylinderFace_31 == NULL)
            {
                OuterCylinderFace_31 = CylinderFace_31;
                OuterCylinderRadius_31 = CylinderRadius_31;
                OuterCylinderDirection_31[0] = CylinderDirection_31[0];
                OuterCylinderDirection_31[1] = CylinderDirection_31[1];
                OuterCylinderDirection_31[2] = CylinderDirection_31[2];
            }
            else
            {
                CylinderDataValid_31 = false;
                break;
            }
        }
        if (!CylinderDataValid_31 || InnerCylinderFace_31 == NULL || OuterCylinderFace_31 == NULL)
        {
            continue;
        }

        //只要求两个圆柱轴线平行，不要求同轴；内圆柱半径应大于外圆柱半径。
        Vector3d InnerAxisDirection_31(InnerCylinderDirection_31[0],
            InnerCylinderDirection_31[1], InnerCylinderDirection_31[2]);
        Vector3d OuterAxisDirection_31(OuterCylinderDirection_31[0],
            OuterCylinderDirection_31[1], OuterCylinderDirection_31[2]);
        double AxisAngle_31 = get_Angle_Two_vector3d(InnerAxisDirection_31, OuterAxisDirection_31);
        AxisAngle_31 = AxisAngle_31 / PI * 180;
        if (!(AxisAngle_31 < 1 || AxisAngle_31 > 179) ||
            InnerCylinderRadius_31 <= OuterCylinderRadius_31)
        {
            continue;
        }

        //内圆柱除底面外必须只连接一个平面，作为外侧顶面。
        std::vector<NXOpen::Face*> InnerCylinderAdjacentFaceVector_31;
        get_Adjacent_Faces(InnerCylinderFace_31, InnerCylinderAdjacentFaceVector_31);
        RemoveDplicateFace(InnerCylinderAdjacentFaceVector_31);
        std::vector<NXOpen::Face*> OuterTopFaceCandidateVector_31;
        for (std::vector<NXOpen::Face*>::size_type j_31 = 0;
            j_31 != InnerCylinderAdjacentFaceVector_31.size(); j_31++)
        {
            NXOpen::Face* CandidateFace_31 = InnerCylinderAdjacentFaceVector_31[j_31];
            if (CandidateFace_31->Tag() != BottomFace_31->Tag() &&
                CandidateFace_31->SolidFaceType() == NXOpen::Face::FaceTypePlanar)
            {
                OuterTopFaceCandidateVector_31.push_back(CandidateFace_31);
            }
        }
        RemoveDplicateFace(OuterTopFaceCandidateVector_31);
        if (OuterTopFaceCandidateVector_31.size() != 1 ||
            InnerCylinderAdjacentFaceVector_31.size() != 2)
        {
            continue;
        }

        //外圆柱除底面外必须只连接一个平面，作为内侧顶面。
        std::vector<NXOpen::Face*> OuterCylinderAdjacentFaceVector_31;
        get_Adjacent_Faces(OuterCylinderFace_31, OuterCylinderAdjacentFaceVector_31);
        RemoveDplicateFace(OuterCylinderAdjacentFaceVector_31);
        std::vector<NXOpen::Face*> InnerTopFaceCandidateVector_31;
        for (std::vector<NXOpen::Face*>::size_type j_31 = 0;
            j_31 != OuterCylinderAdjacentFaceVector_31.size(); j_31++)
        {
            NXOpen::Face* CandidateFace_31 = OuterCylinderAdjacentFaceVector_31[j_31];
            if (CandidateFace_31->Tag() != BottomFace_31->Tag() &&
                CandidateFace_31->SolidFaceType() == NXOpen::Face::FaceTypePlanar)
            {
                InnerTopFaceCandidateVector_31.push_back(CandidateFace_31);
            }
        }
        RemoveDplicateFace(InnerTopFaceCandidateVector_31);
        if (InnerTopFaceCandidateVector_31.size() != 1 ||
            OuterCylinderAdjacentFaceVector_31.size() != 2)
        {
            continue;
        }

        NXOpen::Face* OuterTopFace_31 = OuterTopFaceCandidateVector_31[0];
        NXOpen::Face* InnerTopFace_31 = InnerTopFaceCandidateVector_31[0];

        //两个顶面均须与下陷底面平行。
        int BottomType_31 = 0, BottomNormDirection_31 = 0;
        int OuterTopType_31 = 0, OuterTopNormDirection_31 = 0;
        int InnerTopType_31 = 0, InnerTopNormDirection_31 = 0;
        double BottomPoint_31[3], BottomDirection_31[3], BottomBox_31[6];
        double OuterTopPoint_31[3], OuterTopDirection_31[3], OuterTopBox_31[6];
        double InnerTopPoint_31[3], InnerTopDirection_31[3], InnerTopBox_31[6];
        double BottomRadius_31 = 0.0, BottomRadiusData_31 = 0.0;
        double OuterTopRadius_31 = 0.0, OuterTopRadiusData_31 = 0.0;
        double InnerTopRadius_31 = 0.0, InnerTopRadiusData_31 = 0.0;
        if (UF_MODL_ask_face_data(BottomFace_31->Tag(), &BottomType_31,
            BottomPoint_31, BottomDirection_31, BottomBox_31,
            &BottomRadius_31, &BottomRadiusData_31, &BottomNormDirection_31) != 0 ||
            UF_MODL_ask_face_data(OuterTopFace_31->Tag(), &OuterTopType_31,
            OuterTopPoint_31, OuterTopDirection_31, OuterTopBox_31,
            &OuterTopRadius_31, &OuterTopRadiusData_31, &OuterTopNormDirection_31) != 0 ||
            UF_MODL_ask_face_data(InnerTopFace_31->Tag(), &InnerTopType_31,
            InnerTopPoint_31, InnerTopDirection_31, InnerTopBox_31,
            &InnerTopRadius_31, &InnerTopRadiusData_31, &InnerTopNormDirection_31) != 0)
        {
            continue;
        }

        Vector3d BottomNormal_31(BottomDirection_31[0], BottomDirection_31[1], BottomDirection_31[2]);
        Vector3d OuterTopNormal_31(OuterTopDirection_31[0], OuterTopDirection_31[1], OuterTopDirection_31[2]);
        Vector3d InnerTopNormal_31(InnerTopDirection_31[0], InnerTopDirection_31[1], InnerTopDirection_31[2]);
        double OuterTopAngle_31 = get_Angle_Two_vector3d(BottomNormal_31, OuterTopNormal_31) / PI * 180;
        double InnerTopAngle_31 = get_Angle_Two_vector3d(BottomNormal_31, InnerTopNormal_31) / PI * 180;
        if (!((OuterTopAngle_31 < 1 || OuterTopAngle_31 > 179) &&
            (InnerTopAngle_31 < 1 || InnerTopAngle_31 > 179)))
        {
            continue;
        }

        bool FeatureAlreadyExists_31 = false;
        for (std::vector<std::vector<NXOpen::Face*> >::size_type j_31 = 0;
            j_31 != SealFace_NormalAnnularSubsidence_31.size(); j_31++)
        {
            if (!SealFace_NormalAnnularSubsidence_31[j_31].empty() &&
                SealFace_NormalAnnularSubsidence_31[j_31][0]->Tag() == BottomFace_31->Tag())
            {
                FeatureAlreadyExists_31 = true;
                break;
            }
        }
        if (FeatureAlreadyExists_31)
        {
            continue;
        }

        std::vector<NXOpen::Face*> EachSealFaceVector_31;
        EachSealFaceVector_31.push_back(BottomFace_31);
        EachSealFaceVector_31.push_back(InnerCylinderFace_31);
        EachSealFaceVector_31.push_back(OuterCylinderFace_31);
        EachSealFaceVector_31.push_back(OuterTopFace_31);
        EachSealFaceVector_31.push_back(InnerTopFace_31);
        SealFace_NormalAnnularSubsidence_31.push_back(EachSealFaceVector_31);
    }
}


void CreateNormalAnnularSubsidenceFeature_31(
    const std::vector<std::vector<NXOpen::Face*> >& SealFace_NormalAnnularSubsidence_31,
    std::vector<NormalAnnularSubsidence_31*>& Feature_NormalAnnularSubsidence_31)
{
    for (std::vector<std::vector<NXOpen::Face*> >::size_type i_31 = 0;
        i_31 != SealFace_NormalAnnularSubsidence_31.size(); i_31++)
    {
        if (SealFace_NormalAnnularSubsidence_31[i_31].size() != 5)
        {
            continue;
        }
        NormalAnnularSubsidence_31* Feature_31 = new NormalAnnularSubsidence_31;
        Feature_31->BottomFaceVector.push_back(SealFace_NormalAnnularSubsidence_31[i_31][0]);
        Feature_31->InnerCylinderFaceVector.push_back(SealFace_NormalAnnularSubsidence_31[i_31][1]);
        Feature_31->OuterCylinderFaceVector.push_back(SealFace_NormalAnnularSubsidence_31[i_31][2]);
        Feature_31->OuterTopFaceVector.push_back(SealFace_NormalAnnularSubsidence_31[i_31][3]);
        Feature_31->InnerTopFaceVector.push_back(SealFace_NormalAnnularSubsidence_31[i_31][4]);
        Feature_NormalAnnularSubsidence_31.push_back(Feature_31);
    }
}



//^^^--------------------------------------------31新项目-------------------------------------------------------



//---------------------------------31底部倒圆角环形下陷识别---------------------------------
void BottomFilletAnnularSubsidenceRecognition_31(
    const std::vector<NXOpen::Face*>& CandidateBottomFaces_31,
    std::vector<std::vector<NXOpen::Face*> >& SealFace_BottomFilletAnnularSubsidence_31)
{
    for (std::vector<NXOpen::Face*>::size_type i_31 = 0;
        i_31 != CandidateBottomFaces_31.size(); i_31++)
    {
        NXOpen::Face* BottomFace_31 = CandidateBottomFaces_31[i_31];
        if (BottomFace_31->SolidFaceType() != NXOpen::Face::FaceTypePlanar)
        {
            continue;
        }

        //下陷底面必须恰好与两个SurfaceOfRevolution底部倒角面相邻。
        std::vector<NXOpen::Face*> BottomFilletFaceVector_31;
        get_Adjacent_Faces(BottomFace_31, BottomFilletFaceVector_31);
        RemoveDplicateFace(BottomFilletFaceVector_31);
        if (BottomFilletFaceVector_31.size() != 2)
        {
            continue;
        }
        bool AllBottomFilletsAreRevolution_31 = true;
        for (std::vector<NXOpen::Face*>::size_type j_31 = 0;
            j_31 != BottomFilletFaceVector_31.size(); j_31++)
        {
            if (BottomFilletFaceVector_31[j_31]->SolidFaceType() !=
                NXOpen::Face::FaceTypeSurfaceOfRevolution)
            {
                AllBottomFilletsAreRevolution_31 = false;
                break;
            }
        }
        if (!AllBottomFilletsAreRevolution_31)
        {
            continue;
        }

        NXOpen::Face* InnerBottomFilletFace_31 = NULL;
        NXOpen::Face* OuterBottomFilletFace_31 = NULL;
        NXOpen::Face* InnerCylinderFace_31 = NULL;
        NXOpen::Face* OuterCylinderFace_31 = NULL;
        double InnerCylinderDirection_31[3] = { 0.0, 0.0, 0.0 };
        double OuterCylinderDirection_31[3] = { 0.0, 0.0, 0.0 };
        double InnerCylinderRadius_31 = 0.0;
        double OuterCylinderRadius_31 = 0.0;
        bool CylinderPathValid_31 = true;

        //每个回转面除底面外必须只连接一个完整圆柱面。
        for (std::vector<NXOpen::Face*>::size_type j_31 = 0;
            j_31 != BottomFilletFaceVector_31.size(); j_31++)
        {
            NXOpen::Face* BottomFilletFace_31 = BottomFilletFaceVector_31[j_31];
            std::vector<NXOpen::Face*> FilletAdjacentFaceVector_31;
            get_Adjacent_Faces(BottomFilletFace_31, FilletAdjacentFaceVector_31);
            RemoveDplicateFace(FilletAdjacentFaceVector_31);
            if (FilletAdjacentFaceVector_31.size() != 2)
            {
                CylinderPathValid_31 = false;
                break;
            }

            NXOpen::Face* CylinderFace_31 = NULL;
            for (std::vector<NXOpen::Face*>::size_type k_31 = 0;
                k_31 != FilletAdjacentFaceVector_31.size(); k_31++)
            {
                NXOpen::Face* CandidateFace_31 = FilletAdjacentFaceVector_31[k_31];
                if (CandidateFace_31->Tag() == BottomFace_31->Tag())
                {
                    continue;
                }
                if (CandidateFace_31->SolidFaceType() == NXOpen::Face::FaceTypeCylindrical &&
                    Get_FullCircle_Num1(CandidateFace_31) >= 2)
                {
                    CylinderFace_31 = CandidateFace_31;
                }
            }
            if (CylinderFace_31 == NULL)
            {
                CylinderPathValid_31 = false;
                break;
            }

            int CylinderType_31 = 0, CylinderNormalDirection_31 = 0;
            double CylinderPoint_31[3], CylinderDirection_31[3], CylinderBox_31[6];
            double CylinderRadius_31 = 0.0, CylinderRadiusData_31 = 0.0;
            if (UF_MODL_ask_face_data(CylinderFace_31->Tag(), &CylinderType_31,
                CylinderPoint_31, CylinderDirection_31, CylinderBox_31,
                &CylinderRadius_31, &CylinderRadiusData_31, &CylinderNormalDirection_31) != 0)
            {
                CylinderPathValid_31 = false;
                break;
            }

            if (CylinderNormalDirection_31 == -1 && InnerCylinderFace_31 == NULL)
            {
                InnerBottomFilletFace_31 = BottomFilletFace_31;
                InnerCylinderFace_31 = CylinderFace_31;
                InnerCylinderRadius_31 = CylinderRadius_31;
                InnerCylinderDirection_31[0] = CylinderDirection_31[0];
                InnerCylinderDirection_31[1] = CylinderDirection_31[1];
                InnerCylinderDirection_31[2] = CylinderDirection_31[2];
            }
            else if (CylinderNormalDirection_31 == 1 && OuterCylinderFace_31 == NULL)
            {
                OuterBottomFilletFace_31 = BottomFilletFace_31;
                OuterCylinderFace_31 = CylinderFace_31;
                OuterCylinderRadius_31 = CylinderRadius_31;
                OuterCylinderDirection_31[0] = CylinderDirection_31[0];
                OuterCylinderDirection_31[1] = CylinderDirection_31[1];
                OuterCylinderDirection_31[2] = CylinderDirection_31[2];
            }
            else
            {
                CylinderPathValid_31 = false;
                break;
            }
        }
        if (!CylinderPathValid_31 || InnerCylinderFace_31 == NULL ||
            OuterCylinderFace_31 == NULL)
        {
            continue;
        }

        //两圆柱轴线只要求平行，不要求同轴；内圆柱半径必须更大。
        Vector3d InnerAxisDirection_31(InnerCylinderDirection_31[0],
            InnerCylinderDirection_31[1], InnerCylinderDirection_31[2]);
        Vector3d OuterAxisDirection_31(OuterCylinderDirection_31[0],
            OuterCylinderDirection_31[1], OuterCylinderDirection_31[2]);
        double AxisAngle_31 = get_Angle_Two_vector3d(InnerAxisDirection_31, OuterAxisDirection_31);
        AxisAngle_31 = AxisAngle_31 / PI * 180;
        if (!(AxisAngle_31 < 1 || AxisAngle_31 > 179) ||
            InnerCylinderRadius_31 <= OuterCylinderRadius_31)
        {
            continue;
        }

        //内圆柱除其底部倒角面外必须只连接外侧顶面。
        std::vector<NXOpen::Face*> InnerCylinderAdjacentFaceVector_31;
        get_Adjacent_Faces(InnerCylinderFace_31, InnerCylinderAdjacentFaceVector_31);
        RemoveDplicateFace(InnerCylinderAdjacentFaceVector_31);
        if (InnerCylinderAdjacentFaceVector_31.size() != 2)
        {
            continue;
        }
        NXOpen::Face* OuterTopFace_31 = NULL;
        for (std::vector<NXOpen::Face*>::size_type j_31 = 0;
            j_31 != InnerCylinderAdjacentFaceVector_31.size(); j_31++)
        {
            NXOpen::Face* CandidateFace_31 = InnerCylinderAdjacentFaceVector_31[j_31];
            if (CandidateFace_31->Tag() != InnerBottomFilletFace_31->Tag() &&
                CandidateFace_31->SolidFaceType() == NXOpen::Face::FaceTypePlanar)
            {
                OuterTopFace_31 = CandidateFace_31;
            }
        }
        if (OuterTopFace_31 == NULL)
        {
            continue;
        }

        //外圆柱除其底部倒角面外必须只连接内侧顶面。
        std::vector<NXOpen::Face*> OuterCylinderAdjacentFaceVector_31;
        get_Adjacent_Faces(OuterCylinderFace_31, OuterCylinderAdjacentFaceVector_31);
        RemoveDplicateFace(OuterCylinderAdjacentFaceVector_31);
        if (OuterCylinderAdjacentFaceVector_31.size() != 2)
        {
            continue;
        }
        NXOpen::Face* InnerTopFace_31 = NULL;
        for (std::vector<NXOpen::Face*>::size_type j_31 = 0;
            j_31 != OuterCylinderAdjacentFaceVector_31.size(); j_31++)
        {
            NXOpen::Face* CandidateFace_31 = OuterCylinderAdjacentFaceVector_31[j_31];
            if (CandidateFace_31->Tag() != OuterBottomFilletFace_31->Tag() &&
                CandidateFace_31->SolidFaceType() == NXOpen::Face::FaceTypePlanar)
            {
                InnerTopFace_31 = CandidateFace_31;
            }
        }
        if (InnerTopFace_31 == NULL)
        {
            continue;
        }

        //两个顶面均须与种子底面平行。
        int BottomType_31 = 0, BottomNormDirection_31 = 0;
        int OuterTopType_31 = 0, OuterTopNormDirection_31 = 0;
        int InnerTopType_31 = 0, InnerTopNormDirection_31 = 0;
        double BottomPoint_31[3], BottomDirection_31[3], BottomBox_31[6];
        double OuterTopPoint_31[3], OuterTopDirection_31[3], OuterTopBox_31[6];
        double InnerTopPoint_31[3], InnerTopDirection_31[3], InnerTopBox_31[6];
        double BottomRadius_31 = 0.0, BottomRadiusData_31 = 0.0;
        double OuterTopRadius_31 = 0.0, OuterTopRadiusData_31 = 0.0;
        double InnerTopRadius_31 = 0.0, InnerTopRadiusData_31 = 0.0;
        if (UF_MODL_ask_face_data(BottomFace_31->Tag(), &BottomType_31,
            BottomPoint_31, BottomDirection_31, BottomBox_31,
            &BottomRadius_31, &BottomRadiusData_31, &BottomNormDirection_31) != 0 ||
            UF_MODL_ask_face_data(OuterTopFace_31->Tag(), &OuterTopType_31,
            OuterTopPoint_31, OuterTopDirection_31, OuterTopBox_31,
            &OuterTopRadius_31, &OuterTopRadiusData_31, &OuterTopNormDirection_31) != 0 ||
            UF_MODL_ask_face_data(InnerTopFace_31->Tag(), &InnerTopType_31,
            InnerTopPoint_31, InnerTopDirection_31, InnerTopBox_31,
            &InnerTopRadius_31, &InnerTopRadiusData_31, &InnerTopNormDirection_31) != 0)
        {
            continue;
        }
        Vector3d BottomNormal_31(BottomDirection_31[0], BottomDirection_31[1], BottomDirection_31[2]);
        Vector3d OuterTopNormal_31(OuterTopDirection_31[0], OuterTopDirection_31[1], OuterTopDirection_31[2]);
        Vector3d InnerTopNormal_31(InnerTopDirection_31[0], InnerTopDirection_31[1], InnerTopDirection_31[2]);
        double OuterTopAngle_31 = get_Angle_Two_vector3d(BottomNormal_31, OuterTopNormal_31) / PI * 180;
        double InnerTopAngle_31 = get_Angle_Two_vector3d(BottomNormal_31, InnerTopNormal_31) / PI * 180;
        if (!((OuterTopAngle_31 < 1 || OuterTopAngle_31 > 179) &&
            (InnerTopAngle_31 < 1 || InnerTopAngle_31 > 179)))
        {
            continue;
        }

        bool FeatureAlreadyExists_31 = false;
        for (std::vector<std::vector<NXOpen::Face*> >::size_type j_31 = 0;
            j_31 != SealFace_BottomFilletAnnularSubsidence_31.size(); j_31++)
        {
            if (!SealFace_BottomFilletAnnularSubsidence_31[j_31].empty() &&
                SealFace_BottomFilletAnnularSubsidence_31[j_31][0]->Tag() == BottomFace_31->Tag())
            {
                FeatureAlreadyExists_31 = true;
                break;
            }
        }
        if (FeatureAlreadyExists_31)
        {
            continue;
        }

        std::vector<NXOpen::Face*> EachSealFaceVector_31;
        EachSealFaceVector_31.push_back(BottomFace_31);
        EachSealFaceVector_31.push_back(InnerBottomFilletFace_31);
        EachSealFaceVector_31.push_back(OuterBottomFilletFace_31);
        EachSealFaceVector_31.push_back(InnerCylinderFace_31);
        EachSealFaceVector_31.push_back(OuterCylinderFace_31);
        EachSealFaceVector_31.push_back(OuterTopFace_31);
        EachSealFaceVector_31.push_back(InnerTopFace_31);
        SealFace_BottomFilletAnnularSubsidence_31.push_back(EachSealFaceVector_31);
    }
}


void CreateBottomFilletAnnularSubsidenceFeature_31(
    const std::vector<std::vector<NXOpen::Face*> >& SealFace_BottomFilletAnnularSubsidence_31,
    std::vector<BottomFilletAnnularSubsidence_31*>& Feature_BottomFilletAnnularSubsidence_31)
{
    for (std::vector<std::vector<NXOpen::Face*> >::size_type i_31 = 0;
        i_31 != SealFace_BottomFilletAnnularSubsidence_31.size(); i_31++)
    {
        if (SealFace_BottomFilletAnnularSubsidence_31[i_31].size() != 7)
        {
            continue;
        }
        BottomFilletAnnularSubsidence_31* Feature_31 = new BottomFilletAnnularSubsidence_31;
        Feature_31->BottomFaceVector.push_back(SealFace_BottomFilletAnnularSubsidence_31[i_31][0]);
        Feature_31->BottomFilletFaceVector.push_back(SealFace_BottomFilletAnnularSubsidence_31[i_31][1]);
        Feature_31->BottomFilletFaceVector.push_back(SealFace_BottomFilletAnnularSubsidence_31[i_31][2]);
        Feature_31->InnerCylinderFaceVector.push_back(SealFace_BottomFilletAnnularSubsidence_31[i_31][3]);
        Feature_31->OuterCylinderFaceVector.push_back(SealFace_BottomFilletAnnularSubsidence_31[i_31][4]);
        Feature_31->OuterTopFaceVector.push_back(SealFace_BottomFilletAnnularSubsidence_31[i_31][5]);
        Feature_31->InnerTopFaceVector.push_back(SealFace_BottomFilletAnnularSubsidence_31[i_31][6]);
        Feature_BottomFilletAnnularSubsidence_31.push_back(Feature_31);
    }
}


//---------------------------------31上下倒圆角环形下陷识别---------------------------------
void UpBottomFilletAnnularSubsidenceRecognition_31(
    const std::vector<NXOpen::Face*>& CandidateBottomFaces_31,
    std::vector<std::vector<NXOpen::Face*> >& SealFace_UpBottomFilletAnnularSubsidence_31)
{
    for (std::vector<NXOpen::Face*>::size_type i_31 = 0;
        i_31 != CandidateBottomFaces_31.size(); i_31++)
    {
        NXOpen::Face* BottomFace_31 = CandidateBottomFaces_31[i_31];
        if (BottomFace_31->SolidFaceType() != NXOpen::Face::FaceTypePlanar)
        {
            continue;
        }

        //底面必须恰好连接两个SurfaceOfRevolution底部倒角面。
        std::vector<NXOpen::Face*> BottomFilletFaceVector_31;
        get_Adjacent_Faces(BottomFace_31, BottomFilletFaceVector_31);
        RemoveDplicateFace(BottomFilletFaceVector_31);
        if (BottomFilletFaceVector_31.size() != 2)
        {
            continue;
        }
        bool BottomFilletTypeValid_31 = true;
        for (std::vector<NXOpen::Face*>::size_type j_31 = 0;
            j_31 != BottomFilletFaceVector_31.size(); j_31++)
        {
            if (BottomFilletFaceVector_31[j_31]->SolidFaceType() !=
                NXOpen::Face::FaceTypeSurfaceOfRevolution)
            {
                BottomFilletTypeValid_31 = false;
                break;
            }
        }
        if (!BottomFilletTypeValid_31)
        {
            continue;
        }

        NXOpen::Face* InnerBottomFilletFace_31 = NULL;
        NXOpen::Face* OuterBottomFilletFace_31 = NULL;
        NXOpen::Face* InnerCylinderFace_31 = NULL;
        NXOpen::Face* OuterCylinderFace_31 = NULL;
        double InnerCylinderDirection_31[3] = { 0.0, 0.0, 0.0 };
        double OuterCylinderDirection_31[3] = { 0.0, 0.0, 0.0 };
        double InnerCylinderRadius_31 = 0.0;
        double OuterCylinderRadius_31 = 0.0;
        bool BottomPathValid_31 = true;

        //两个底部回转面各自只连接种子底面和一个完整圆柱面。
        for (std::vector<NXOpen::Face*>::size_type j_31 = 0;
            j_31 != BottomFilletFaceVector_31.size(); j_31++)
        {
            NXOpen::Face* BottomFilletFace_31 = BottomFilletFaceVector_31[j_31];
            std::vector<NXOpen::Face*> FilletAdjacentFaceVector_31;
            get_Adjacent_Faces(BottomFilletFace_31, FilletAdjacentFaceVector_31);
            RemoveDplicateFace(FilletAdjacentFaceVector_31);
            if (FilletAdjacentFaceVector_31.size() != 2)
            {
                BottomPathValid_31 = false;
                break;
            }

            NXOpen::Face* CylinderFace_31 = NULL;
            for (std::vector<NXOpen::Face*>::size_type k_31 = 0;
                k_31 != FilletAdjacentFaceVector_31.size(); k_31++)
            {
                NXOpen::Face* CandidateFace_31 = FilletAdjacentFaceVector_31[k_31];
                if (CandidateFace_31->Tag() != BottomFace_31->Tag() &&
                    CandidateFace_31->SolidFaceType() == NXOpen::Face::FaceTypeCylindrical &&
                    Get_FullCircle_Num1(CandidateFace_31) >= 2)
                {
                    CylinderFace_31 = CandidateFace_31;
                }
            }
            if (CylinderFace_31 == NULL)
            {
                BottomPathValid_31 = false;
                break;
            }

            int CylinderType_31 = 0, CylinderNormalDirection_31 = 0;
            double CylinderPoint_31[3], CylinderDirection_31[3], CylinderBox_31[6];
            double CylinderRadius_31 = 0.0, CylinderRadiusData_31 = 0.0;
            if (UF_MODL_ask_face_data(CylinderFace_31->Tag(), &CylinderType_31,
                CylinderPoint_31, CylinderDirection_31, CylinderBox_31,
                &CylinderRadius_31, &CylinderRadiusData_31, &CylinderNormalDirection_31) != 0)
            {
                BottomPathValid_31 = false;
                break;
            }

            if (CylinderNormalDirection_31 == -1 && InnerCylinderFace_31 == NULL)
            {
                InnerBottomFilletFace_31 = BottomFilletFace_31;
                InnerCylinderFace_31 = CylinderFace_31;
                InnerCylinderRadius_31 = CylinderRadius_31;
                InnerCylinderDirection_31[0] = CylinderDirection_31[0];
                InnerCylinderDirection_31[1] = CylinderDirection_31[1];
                InnerCylinderDirection_31[2] = CylinderDirection_31[2];
            }
            else if (CylinderNormalDirection_31 == 1 && OuterCylinderFace_31 == NULL)
            {
                OuterBottomFilletFace_31 = BottomFilletFace_31;
                OuterCylinderFace_31 = CylinderFace_31;
                OuterCylinderRadius_31 = CylinderRadius_31;
                OuterCylinderDirection_31[0] = CylinderDirection_31[0];
                OuterCylinderDirection_31[1] = CylinderDirection_31[1];
                OuterCylinderDirection_31[2] = CylinderDirection_31[2];
            }
            else
            {
                BottomPathValid_31 = false;
                break;
            }
        }
        if (!BottomPathValid_31 || InnerCylinderFace_31 == NULL ||
            OuterCylinderFace_31 == NULL)
        {
            continue;
        }

        //两圆柱轴线只要求平行，不要求同轴；内圆柱半径必须更大。
        Vector3d InnerAxisDirection_31(InnerCylinderDirection_31[0],
            InnerCylinderDirection_31[1], InnerCylinderDirection_31[2]);
        Vector3d OuterAxisDirection_31(OuterCylinderDirection_31[0],
            OuterCylinderDirection_31[1], OuterCylinderDirection_31[2]);
        double AxisAngle_31 = get_Angle_Two_vector3d(InnerAxisDirection_31, OuterAxisDirection_31);
        AxisAngle_31 = AxisAngle_31 / PI * 180;
        if (!(AxisAngle_31 < 1 || AxisAngle_31 > 179) ||
            InnerCylinderRadius_31 <= OuterCylinderRadius_31)
        {
            continue;
        }

        //内、外圆柱除底部倒角面外，必须各自只连接一个顶部回转倒角面。
        NXOpen::Face* InnerTopFilletFace_31 = NULL;
        NXOpen::Face* OuterTopFilletFace_31 = NULL;
        std::vector<NXOpen::Face*> InnerCylinderAdjacentFaceVector_31;
        get_Adjacent_Faces(InnerCylinderFace_31, InnerCylinderAdjacentFaceVector_31);
        RemoveDplicateFace(InnerCylinderAdjacentFaceVector_31);
        if (InnerCylinderAdjacentFaceVector_31.size() != 2)
        {
            continue;
        }
        for (std::vector<NXOpen::Face*>::size_type j_31 = 0;
            j_31 != InnerCylinderAdjacentFaceVector_31.size(); j_31++)
        {
            NXOpen::Face* CandidateFace_31 = InnerCylinderAdjacentFaceVector_31[j_31];
            if (CandidateFace_31->Tag() != InnerBottomFilletFace_31->Tag() &&
                CandidateFace_31->SolidFaceType() == NXOpen::Face::FaceTypeSurfaceOfRevolution)
            {
                InnerTopFilletFace_31 = CandidateFace_31;
            }
        }
        if (InnerTopFilletFace_31 == NULL)
        {
            continue;
        }

        std::vector<NXOpen::Face*> OuterCylinderAdjacentFaceVector_31;
        get_Adjacent_Faces(OuterCylinderFace_31, OuterCylinderAdjacentFaceVector_31);
        RemoveDplicateFace(OuterCylinderAdjacentFaceVector_31);
        if (OuterCylinderAdjacentFaceVector_31.size() != 2)
        {
            continue;
        }
        for (std::vector<NXOpen::Face*>::size_type j_31 = 0;
            j_31 != OuterCylinderAdjacentFaceVector_31.size(); j_31++)
        {
            NXOpen::Face* CandidateFace_31 = OuterCylinderAdjacentFaceVector_31[j_31];
            if (CandidateFace_31->Tag() != OuterBottomFilletFace_31->Tag() &&
                CandidateFace_31->SolidFaceType() == NXOpen::Face::FaceTypeSurfaceOfRevolution)
            {
                OuterTopFilletFace_31 = CandidateFace_31;
            }
        }
        if (OuterTopFilletFace_31 == NULL)
        {
            continue;
        }

        //两个顶部回转面除圆柱面外，各自必须只连接一个平面。
        NXOpen::Face* OuterTopFace_31 = NULL;
        std::vector<NXOpen::Face*> InnerTopFilletAdjacentFaceVector_31;
        get_Adjacent_Faces(InnerTopFilletFace_31, InnerTopFilletAdjacentFaceVector_31);
        RemoveDplicateFace(InnerTopFilletAdjacentFaceVector_31);
        if (InnerTopFilletAdjacentFaceVector_31.size() != 2)
        {
            continue;
        }
        for (std::vector<NXOpen::Face*>::size_type j_31 = 0;
            j_31 != InnerTopFilletAdjacentFaceVector_31.size(); j_31++)
        {
            NXOpen::Face* CandidateFace_31 = InnerTopFilletAdjacentFaceVector_31[j_31];
            if (CandidateFace_31->Tag() != InnerCylinderFace_31->Tag() &&
                CandidateFace_31->SolidFaceType() == NXOpen::Face::FaceTypePlanar)
            {
                OuterTopFace_31 = CandidateFace_31;
            }
        }
        if (OuterTopFace_31 == NULL)
        {
            continue;
        }

        NXOpen::Face* InnerTopFace_31 = NULL;
        std::vector<NXOpen::Face*> OuterTopFilletAdjacentFaceVector_31;
        get_Adjacent_Faces(OuterTopFilletFace_31, OuterTopFilletAdjacentFaceVector_31);
        RemoveDplicateFace(OuterTopFilletAdjacentFaceVector_31);
        if (OuterTopFilletAdjacentFaceVector_31.size() != 2)
        {
            continue;
        }
        for (std::vector<NXOpen::Face*>::size_type j_31 = 0;
            j_31 != OuterTopFilletAdjacentFaceVector_31.size(); j_31++)
        {
            NXOpen::Face* CandidateFace_31 = OuterTopFilletAdjacentFaceVector_31[j_31];
            if (CandidateFace_31->Tag() != OuterCylinderFace_31->Tag() &&
                CandidateFace_31->SolidFaceType() == NXOpen::Face::FaceTypePlanar)
            {
                InnerTopFace_31 = CandidateFace_31;
            }
        }
        if (InnerTopFace_31 == NULL)
        {
            continue;
        }

        //两个顶面均须与种子底面平行。
        int BottomType_31 = 0, BottomNormDirection_31 = 0;
        int OuterTopType_31 = 0, OuterTopNormDirection_31 = 0;
        int InnerTopType_31 = 0, InnerTopNormDirection_31 = 0;
        double BottomPoint_31[3], BottomDirection_31[3], BottomBox_31[6];
        double OuterTopPoint_31[3], OuterTopDirection_31[3], OuterTopBox_31[6];
        double InnerTopPoint_31[3], InnerTopDirection_31[3], InnerTopBox_31[6];
        double BottomRadius_31 = 0.0, BottomRadiusData_31 = 0.0;
        double OuterTopRadius_31 = 0.0, OuterTopRadiusData_31 = 0.0;
        double InnerTopRadius_31 = 0.0, InnerTopRadiusData_31 = 0.0;
        if (UF_MODL_ask_face_data(BottomFace_31->Tag(), &BottomType_31,
            BottomPoint_31, BottomDirection_31, BottomBox_31,
            &BottomRadius_31, &BottomRadiusData_31, &BottomNormDirection_31) != 0 ||
            UF_MODL_ask_face_data(OuterTopFace_31->Tag(), &OuterTopType_31,
            OuterTopPoint_31, OuterTopDirection_31, OuterTopBox_31,
            &OuterTopRadius_31, &OuterTopRadiusData_31, &OuterTopNormDirection_31) != 0 ||
            UF_MODL_ask_face_data(InnerTopFace_31->Tag(), &InnerTopType_31,
            InnerTopPoint_31, InnerTopDirection_31, InnerTopBox_31,
            &InnerTopRadius_31, &InnerTopRadiusData_31, &InnerTopNormDirection_31) != 0)
        {
            continue;
        }
        Vector3d BottomNormal_31(BottomDirection_31[0], BottomDirection_31[1], BottomDirection_31[2]);
        Vector3d OuterTopNormal_31(OuterTopDirection_31[0], OuterTopDirection_31[1], OuterTopDirection_31[2]);
        Vector3d InnerTopNormal_31(InnerTopDirection_31[0], InnerTopDirection_31[1], InnerTopDirection_31[2]);
        double OuterTopAngle_31 = get_Angle_Two_vector3d(BottomNormal_31, OuterTopNormal_31) / PI * 180;
        double InnerTopAngle_31 = get_Angle_Two_vector3d(BottomNormal_31, InnerTopNormal_31) / PI * 180;
        if (!((OuterTopAngle_31 < 1 || OuterTopAngle_31 > 179) &&
            (InnerTopAngle_31 < 1 || InnerTopAngle_31 > 179)))
        {
            continue;
        }

        bool FeatureAlreadyExists_31 = false;
        for (std::vector<std::vector<NXOpen::Face*> >::size_type j_31 = 0;
            j_31 != SealFace_UpBottomFilletAnnularSubsidence_31.size(); j_31++)
        {
            if (!SealFace_UpBottomFilletAnnularSubsidence_31[j_31].empty() &&
                SealFace_UpBottomFilletAnnularSubsidence_31[j_31][0]->Tag() == BottomFace_31->Tag())
            {
                FeatureAlreadyExists_31 = true;
                break;
            }
        }
        if (FeatureAlreadyExists_31)
        {
            continue;
        }

        std::vector<NXOpen::Face*> EachSealFaceVector_31;
        EachSealFaceVector_31.push_back(BottomFace_31);
        EachSealFaceVector_31.push_back(InnerBottomFilletFace_31);
        EachSealFaceVector_31.push_back(OuterBottomFilletFace_31);
        EachSealFaceVector_31.push_back(InnerTopFilletFace_31);
        EachSealFaceVector_31.push_back(OuterTopFilletFace_31);
        EachSealFaceVector_31.push_back(InnerCylinderFace_31);
        EachSealFaceVector_31.push_back(OuterCylinderFace_31);
        EachSealFaceVector_31.push_back(OuterTopFace_31);
        EachSealFaceVector_31.push_back(InnerTopFace_31);
        SealFace_UpBottomFilletAnnularSubsidence_31.push_back(EachSealFaceVector_31);
    }
}


void CreateUpBottomFilletAnnularSubsidenceFeature_31(
    const std::vector<std::vector<NXOpen::Face*> >& SealFace_UpBottomFilletAnnularSubsidence_31,
    std::vector<UpBottomFilletAnnularSubsidence_31*>& Feature_UpBottomFilletAnnularSubsidence_31)
{
    for (std::vector<std::vector<NXOpen::Face*> >::size_type i_31 = 0;
        i_31 != SealFace_UpBottomFilletAnnularSubsidence_31.size(); i_31++)
    {
        if (SealFace_UpBottomFilletAnnularSubsidence_31[i_31].size() != 9)
        {
            continue;
        }
        UpBottomFilletAnnularSubsidence_31* Feature_31 = new UpBottomFilletAnnularSubsidence_31;
        Feature_31->BottomFaceVector.push_back(SealFace_UpBottomFilletAnnularSubsidence_31[i_31][0]);
        Feature_31->BottomFilletFaceVector.push_back(SealFace_UpBottomFilletAnnularSubsidence_31[i_31][1]);
        Feature_31->BottomFilletFaceVector.push_back(SealFace_UpBottomFilletAnnularSubsidence_31[i_31][2]);
        Feature_31->TopFilletFaceVector.push_back(SealFace_UpBottomFilletAnnularSubsidence_31[i_31][3]);
        Feature_31->TopFilletFaceVector.push_back(SealFace_UpBottomFilletAnnularSubsidence_31[i_31][4]);
        Feature_31->InnerCylinderFaceVector.push_back(SealFace_UpBottomFilletAnnularSubsidence_31[i_31][5]);
        Feature_31->OuterCylinderFaceVector.push_back(SealFace_UpBottomFilletAnnularSubsidence_31[i_31][6]);
        Feature_31->OuterTopFaceVector.push_back(SealFace_UpBottomFilletAnnularSubsidence_31[i_31][7]);
        Feature_31->InnerTopFaceVector.push_back(SealFace_UpBottomFilletAnnularSubsidence_31[i_31][8]);
        Feature_UpBottomFilletAnnularSubsidence_31.push_back(Feature_31);
    }
}


void OtherHoleRecognition1(std::vector<Face*>AllFaces, std::vector<NXOpen::Face*>&SealFace_otherHole1,
						   std::vector<NXOpen::Face*>&SealFace_otherHole2,
						   std::vector<NXOpen::Face*>&SealFace_otherHole3)//其它孔)
{
	/*uc1601("进入识别", 1);*/

	for (std::vector<Face*>::size_type i = 0; i != AllFaces.size(); i++)
	{
		/*uc1601("进入for", 1);*/
		
		

		Face*EachFace;
		EachFace = AllFaces[i];

		/*UF_OBJ_set_color(EachFace->Tag(), 50);*/

		double Rad;
		get_face_maxRad(EachFace, Rad);

		std::vector<Edge*>EachFace_EdgeVector;
		EachFace_EdgeVector = EachFace->GetEdges();
		if (EachFace_EdgeVector.size() > 42) //增大容错
		{
			continue;
		}


		else if (EachFace_EdgeVector.size() > 1 && EachFace_EdgeVector.size() <= 42 && EachFace->SolidFaceType() == Face::FaceTypeCylindrical && Rad <100)
		{
			if (EachFace_EdgeVector.size() == 2)
			{

				Edge*RightEdge; Edge*WrongEdge;

				if (IsCircleEdgeComplete(EachFace_EdgeVector[0]) == 1 && IsCircleEdgeComplete(EachFace_EdgeVector[1]) == 1)//两侧完整圆
				{
					{
						//双侧直角，边中心点与坐标原点距离找寻外侧和内侧边 
						double point[3]; point[0] = 0.0; point[1] = 0.0; point[2] = 0.0;
						UF_EVAL_arc_t arc_1;
						UF_EVAL_arc_t arc_2;//定义圆
						UF_EVAL_p_t evaluator_1 = NULL;
						UF_EVAL_p_t evaluator_2 = NULL;
						double distance1 = 0; double distance2 = 0;
						UF_EVAL_initialize(EachFace_EdgeVector[0]->Tag(), &evaluator_1);
						UF_EVAL_initialize(EachFace_EdgeVector[1]->Tag(), &evaluator_2);
						UF_EVAL_ask_arc(evaluator_1, &arc_1);
						UF_EVAL_ask_arc(evaluator_2, &arc_2);
						UF_VEC3_distance(arc_1.center, point, &distance1);//把两个点的连线距离赋值到cydistance1里面
						UF_VEC3_distance(arc_2.center, point, &distance2);
						if (distance1 > distance2)
						{
							RightEdge = EachFace_EdgeVector[0];
							WrongEdge = EachFace_EdgeVector[1];
						}
						else
						{
							RightEdge = EachFace_EdgeVector[1];
							WrongEdge = EachFace_EdgeVector[0];
						}
					}
				}

				else  if (IsCircleEdgeComplete(EachFace_EdgeVector[0]) == 0 && IsCircleEdgeComplete(EachFace_EdgeVector[1]) == 1)//单侧完整圆弧
				{
					/*UF_OBJ_set_color(EachFace->Tag(), 70);*/
					RightEdge = EachFace_EdgeVector[1];
					WrongEdge = EachFace_EdgeVector[0];
				}
				else  if (IsCircleEdgeComplete(EachFace_EdgeVector[0]) == 1 && IsCircleEdgeComplete(EachFace_EdgeVector[1]) == 0)//单侧完整圆弧
				{
					/*UF_OBJ_set_color(EachFace->Tag(), 70);*/
					RightEdge = EachFace_EdgeVector[0];
					WrongEdge = EachFace_EdgeVector[1];
				}

				Face *InsideFace; Face *OutsideFace;//种子面的内外邻面
				GetOneAdjacentFace(WrongEdge, EachFace, InsideFace);
				GetOneAdjacentFace(RightEdge, EachFace, OutsideFace);
				/*continue;*/
				if (OutsideFace->SolidFaceType() == Face::FaceTypeConical || OutsideFace->SolidFaceType() == Face::FaceTypeSurfaceOfRevolution || OutsideFace->SolidFaceType() == Face::FaceTypePlanar)
				{
					SealFace_otherHole3.push_back(EachFace);
					continue;
				}


			}

			if (EachFace_EdgeVector.size() > 2) 
			{
				for (std::vector<Edge*>::size_type i = 0; i != EachFace_EdgeVector.size(); i++)
				{
					if (IsCircleEdgeComplete(EachFace_EdgeVector[i]) == 1)
					{
						SealFace_otherHole3.push_back(EachFace);
						continue;
					}
					

					/*uc1601("保存种子面2", 1);*/
				}
			}			
		}

		if (EachFace_EdgeVector.size() == 2 && Rad <100) //仅用来点亮
		{		
			if (EachFace->SolidFaceType() == Face::FaceTypeCylindrical )
			{
				SealFace_otherHole1.push_back(EachFace);
				/*uc1601("保存种子面3", 1);*/
			}				
		}




		//else if (EachFace_EdgeVector.size() == 2) //内平面孔
		//{
		//	Edge*RightEdge; Edge*WrongEdge;
		//	//这里是找寻外侧和内侧边   直角边有整圆，圆角边没有
		//	if (IsCircleEdgeComplete(EachFace_EdgeVector[0]) == 0 && IsCircleEdgeComplete(EachFace_EdgeVector[1]) == 0)//两侧都无完整圆
		//	{
		//		
		//		if (EachFace->SolidFaceType() == Face::FaceTypeCylindrical)
		//			SealFace_otherHole1.push_back(EachFace);
		//	
		//	}

		//	else if (IsCircleEdgeComplete(EachFace_EdgeVector[0]) == 1 && IsCircleEdgeComplete(EachFace_EdgeVector[1]) == 1)//两侧完整圆
		//	{
		//		{
		//			//双侧直角，边中心点与坐标原点距离找寻外侧和内侧边 
		//			double point[3]; point[0] = 0.0; point[1] = 0.0; point[2] = 0.0;
		//			UF_EVAL_arc_t arc_1;
		//			UF_EVAL_arc_t arc_2;//定义圆
		//			UF_EVAL_p_t evaluator_1 = NULL;
		//			UF_EVAL_p_t evaluator_2 = NULL;
		//			double distance1 = 0; double distance2 = 0;
		//			UF_EVAL_initialize(EachFace_EdgeVector[0]->Tag(), &evaluator_1);
		//			UF_EVAL_initialize(EachFace_EdgeVector[1]->Tag(), &evaluator_2);
		//			UF_EVAL_ask_arc(evaluator_1, &arc_1);
		//			UF_EVAL_ask_arc(evaluator_2, &arc_2);
		//			UF_VEC3_distance(arc_1.center, point, &distance1);//把两个点的连线距离赋值到cydistance1里面
		//			UF_VEC3_distance(arc_2.center, point, &distance2);
		//			if (distance1 > distance2)
		//			{
		//				RightEdge = EachFace_EdgeVector[0];
		//				WrongEdge = EachFace_EdgeVector[1];
		//			}
		//			else
		//			{
		//				RightEdge = EachFace_EdgeVector[1];
		//				WrongEdge = EachFace_EdgeVector[0];
		//			}
		//		}
		//	}

		//	else  if (IsCircleEdgeComplete(EachFace_EdgeVector[0]) == 0 && IsCircleEdgeComplete(EachFace_EdgeVector[1]) == 1)//单侧完整圆弧
		//	{
		//		/*UF_OBJ_set_color(EachFace->Tag(), 70);*/
		//		RightEdge = EachFace_EdgeVector[1];
		//		WrongEdge = EachFace_EdgeVector[0];
		//	}
		//	else  if (IsCircleEdgeComplete(EachFace_EdgeVector[0]) == 1 && IsCircleEdgeComplete(EachFace_EdgeVector[1]) == 0)//单侧完整圆弧
		//	{
		//		/*UF_OBJ_set_color(EachFace->Tag(), 70);*/
		//		RightEdge = EachFace_EdgeVector[0];
		//		WrongEdge = EachFace_EdgeVector[1];
		//	}

		//	Face *InsideFace; Face *OutsideFace;//种子面的内外邻面
		//	GetOneAdjacentFace(WrongEdge, EachFace, OutsideFace);
		//	GetOneAdjacentFace(RightEdge, EachFace, InsideFace);

		//	if (InsideFace->SolidFaceType() == Face::FaceTypeConical)
		//	{
		//		if (OutsideFace->SolidFaceType() == Face::FaceTypePlanar)
		//		{
		//			SealFace_otherHole2.push_back(EachFace);//凸台单侧直角通孔
		//		}
		//		else if (OutsideFace->SolidFaceType() == Face::FaceTypeConical || OutsideFace->SolidFaceType() == Face::FaceTypeCylindrical ||
		//			OutsideFace->SolidFaceType() == Face::FaceTypeSurfaceOfRevolution ||
		//			OutsideFace->SolidFaceType() == Face::FaceTypeParametric || OutsideFace->SolidFaceType() == Face::FaceTypeBlending)
		//		{
		//			double Rad;
		//			get_face_maxRad(OutsideFace, Rad);
		//			if (Rad > 100)
		//			{
		//				SealFace_otherHole2.push_back(EachFace);//凸台单侧直角通孔
		//			}
		//			else
		//			{
		//				if (OutsideFace->SolidFaceType() == Face::FaceTypeConical)
		//				{
		//					std::vector<Edge*> BlindConcialEdge;
		//					BlindConcialEdge.clear();
		//					BlindConcialEdge = OutsideFace->GetEdges();
		//					if (BlindConcialEdge.size() == 1)
		//					{
		//						SealFace_otherHole2.push_back(EachFace);//凸台倒斜角盲孔)
		//					}
		//					else
		//					{
		//						SealFace_otherHole2.push_back(EachFace);//凸台双侧直角通孔
		//					}
		//				}
		//				else if (OutsideFace->SolidFaceType() == Face::FaceTypeParametric)
		//				{
		//					SealFace_otherHole2.push_back(EachFace);//凸台双侧直角通孔
		//				}
		//				else if (OutsideFace->SolidFaceType() == Face::FaceTypeBlending)
		//				{
		//					SealFace_otherHole2.push_back(EachFace);//凸台单侧直角单侧圆角通孔)
		//				}
		//			}
		//		}
		//	}

		//	else if (InsideFace->SolidFaceType() == Face::FaceTypeSurfaceOfRevolution)
		//	{
		//		if (OutsideFace->SolidFaceType() == Face::FaceTypeSurfaceOfRevolution ||
		//			OutsideFace->SolidFaceType() == Face::FaceTypeBlending)
		//		{
		//			SealFace_otherHole2.push_back(EachFace);//凸台双侧圆角通孔
		//		}
		//		else if (OutsideFace->SolidFaceType() == Face::FaceTypeConical ||
		//			OutsideFace->SolidFaceType() == Face::FaceTypeCylindrical)
		//		{//圆锥可能是直角面，构成单侧直角单侧圆角
		//			double rad;
		//			get_face_maxRad(OutsideFace, rad);

		//			if (rad < 100)
		//			{
		//				SealFace_otherHole2.push_back(EachFace);//凸台单侧直角单侧圆角通孔
		//			}
		//		}
		//	}
		//	else if (InsideFace->SolidFaceType() == Face::FaceTypePlanar)
		//	{
		//		Face*TempFace;
		//		Get_Next_Face(InsideFace, EachFace, TempFace);
		//		if (TempFace != InsideFace)
		//		{
		//			int type = 0;       //判断面类型
		//			int norm_dir = 0;   //-1=外R，0=内R
		//			double point[3];  //轴中心 点
		//			double dir[3];    //轴方向
		//			double box[6];    //极点坐标
		//			double radius;    //半径 圆锥=最小半径 + 最大半径 /2
		//			double rad_data;

		//			UF_MODL_ask_face_data(TempFace->Tag(), &type, point, dir, box, &radius, &rad_data, &norm_dir);

		//			if (type == 16 && norm_dir == -1)
		//			{
		//				continue;
		//			}//排除复合无圆角孔
		//			if (type == 19)
		//			{
		//				continue;//多层孔
		//			}
		//		}
		//		if (OutsideFace->SolidFaceType() == Face::FaceTypePlanar)
		//		{

		//			std::vector<Edge*> PlannerFaceEdge;
		//			PlannerFaceEdge.clear();
		//			PlannerFaceEdge = OutsideFace->GetEdges();
		//			if (PlannerFaceEdge.size() < 3)//排除外宽内窄孔上顶面
		//			{
		//				continue;
		//			}//排除复合无圆角孔

		//			SealFace_otherHole2.push_back(EachFace);

		//		}

		//		else if (OutsideFace->SolidFaceType() == Face::FaceTypeCylindrical ||
		//			OutsideFace->SolidFaceType() == Face::FaceTypeConical)
		//		{

		//			std::vector<Edge*> ConcialFaceEdge;
		//			ConcialFaceEdge = OutsideFace->GetEdges();
		//			if (ConcialFaceEdge.size() == 2)
		//			{
		//				continue;
		//			}

		//			else if (ConcialFaceEdge.size() == 1)//有可能外平面内侧倒直角，现在还没有
		//			{
		//				SealFace_otherHole2.push_back(EachFace);
		//			}
		//			else
		//			{
		//				SealFace_otherHole2.push_back(EachFace);
		//			}

		//		}
		//	}
		//}
		//else
		//{
		//	continue;
		//}
	}
}


//凸台复合孔识别  这个识别时间长
void BossCombineHoleRecognition(std::vector<Face*>AllFaces, std::vector<Face*>&LeftSealHole_FaceVector,
	std::vector<NXOpen::Face*>&SealFace_BossManyLayerHole,
	std::vector<NXOpen::Face*>&SealFace_BossOutsideWideCombineHole,
	std::vector<NXOpen::Face*>&SealFace_BossInsideWideCombineHole,
	std::vector<NXOpen::Face*>&SealFace_BossMidCricleCombineHole)
{
	//===============================DEFINE PROGRESS Begin===================================================================
	//char *library_name = "D:\\ug10\\UGII\\libdisp.dll";
	//typedef void(*create_progress_bar)(int v1, bool v2, long *v3);//定义传参
	//create_progress_bar MT_create_progress_bar = NULL;
	//UF_load_library(library_name, "?MT_create_progress_bar@@YA_NH_NPEAJ@Z", (UF_load_f_p_t *)&MT_create_progress_bar);
	//typedef void(*set_progress_pos)(long *v1, int v2);//定义传参
	//set_progress_pos MT_set_progress_pos = NULL;
	//UF_load_library(library_name, "?MT_set_progress_pos@@YAXPEAJH@Z", (UF_load_f_p_t *)&MT_set_progress_pos);
	//typedef void(*show_progress_bar)(long *v1);//定义传参
	//show_progress_bar MT_show_progress_bar = NULL;
	//UF_load_library(library_name, "?MT_show_progress_bar@@YAXPEAJ@Z", (UF_load_f_p_t *)&MT_show_progress_bar);
	//typedef void(*set_progress_range)(long *v1, int v2, int v3);//定义传参
	//set_progress_range MT_set_progress_range = NULL;
	//UF_load_library(library_name, "?MT_set_progress_range@@YAXPEAJHH@Z", (UF_load_f_p_t *)&MT_set_progress_range);
	//typedef __int64(*ask_progress_cue_context)(void);//定义传参
	//ask_progress_cue_context MT_ask_progress_cue_context = NULL;
	//UF_load_library(library_name, "?MT_ask_progress_cue_context@@YAHXZ", (UF_load_f_p_t *)&MT_ask_progress_cue_context);
	//typedef __int64(*delete_progress_bar)(long *v1);//定义传参
	//delete_progress_bar MT_delete_progress_bar = NULL;
	//UF_load_library(library_name, "?MT_delete_progress_bar@@YAXPEAJ@Z", (UF_load_f_p_t *)&MT_delete_progress_bar);
	//typedef __int64(*set_progress_text)(long *v1, char *v2, bool v3);//定义传参
	//set_progress_text MT_set_progress_text = NULL;
	//UF_load_library(library_name, "?MT_set_progress_text@@YAXPEAJPEAD_N@Z", (UF_load_f_p_t *)&MT_set_progress_text);
	//if (MT_ask_progress_cue_context == NULL || MT_create_progress_bar == NULL || MT_show_progress_bar == NULL
	//	|| MT_set_progress_text == NULL || MT_set_progress_range == NULL || MT_set_progress_pos == NULL
	//	|| MT_delete_progress_bar == NULL)
	//{
	//	uc1601("进度条报错提示", 1);
	//	return;
	//}

	//__int64 cc = MT_ask_progress_cue_context();
	//long aa = 0;
	//MT_create_progress_bar(cc, true, &aa);//true和false控制是否显示百分比数字
	//MT_show_progress_bar(&aa);
	//MT_set_progress_text(&aa, "Loading", true);//此处用中文好像不显示

	//int num0=AllFaces.size()-1;
	//MT_set_progress_range(&aa, 0, num0);
	//int NowNum=0;
	//===============================DEFINE PROGRESS END===================================================================
	for (std::vector<Face*>::size_type i = 0; i != AllFaces.size(); i++)
	{
		/*MT_set_progress_pos(&aa, NowNum++);*/
		/*UF_UI_set_status("凸台复合孔特征识别");*/
		Face*EachFace;
		EachFace = AllFaces[i];

		std::vector<Edge*>EachFace_EdgeVector;
		EachFace_EdgeVector = EachFace->GetEdges();
		if (EachFace_EdgeVector.size() != 2)
		{
			continue;
		}//凸台孔种子面的边必须是两个

		Edge*RightEdge; Edge*WrongEdge;
		//这里是找寻外侧和内侧边
		if (IsCircleEdgeComplete(EachFace_EdgeVector[0]) == 0 && IsCircleEdgeComplete(EachFace_EdgeVector[1]) == 0)//两侧均为不完整圆弧
		{
			continue;
		}
		else if (IsCircleEdgeComplete(EachFace_EdgeVector[0]) && IsCircleEdgeComplete(EachFace_EdgeVector[1]))//两侧均为完整圆弧
		{
			double point[3]; point[0] = 0.0; point[1] = 0.0; point[2] = 0.0;
			UF_EVAL_arc_t arc_1;
			UF_EVAL_arc_t arc_2;//定义圆
			UF_EVAL_p_t evaluator_1 = NULL;
			UF_EVAL_p_t evaluator_2 = NULL;
			double distance1 = 0; double distance2 = 0;
			UF_EVAL_initialize(EachFace_EdgeVector[0]->Tag(), &evaluator_1);
			UF_EVAL_initialize(EachFace_EdgeVector[1]->Tag(), &evaluator_2);
			UF_EVAL_ask_arc(evaluator_1, &arc_1);
			UF_EVAL_ask_arc(evaluator_2, &arc_2);
			UF_VEC3_distance(arc_1.center, point, &distance1);//把两个点的连线距离赋值到cydistance1里面
			UF_VEC3_distance(arc_2.center, point, &distance2);
			if (distance1>distance2)
			{
				RightEdge = EachFace_EdgeVector[0];
				WrongEdge = EachFace_EdgeVector[1];
			}
			else
			{
				RightEdge = EachFace_EdgeVector[1];
				WrongEdge = EachFace_EdgeVector[0];
			}
		}
		else  if (IsCircleEdgeComplete(EachFace_EdgeVector[0]) == 0 && IsCircleEdgeComplete(EachFace_EdgeVector[1]) == 1)//单侧完整圆弧
		{
			RightEdge = EachFace_EdgeVector[1];
			WrongEdge = EachFace_EdgeVector[0];
		}
		else  if (IsCircleEdgeComplete(EachFace_EdgeVector[0]) == 1 && IsCircleEdgeComplete(EachFace_EdgeVector[1]) == 0)//单侧完整圆弧
		{
			RightEdge = EachFace_EdgeVector[0];
			WrongEdge = EachFace_EdgeVector[1];
		}

		Face *InsideFace; Face *OutsideFace;//种子面的内外邻面
		GetOneAdjacentFace(WrongEdge, EachFace, InsideFace);
		GetOneAdjacentFace(RightEdge, EachFace, OutsideFace);

		if (InsideFace->SolidFaceType() == Face::FaceTypeConical)//有一种特殊的中间没有平面，直接是锥面,此种孔判断Inside和OutsideFace也相反
		{
			Face*MidFace;
			Get_Next_Face(InsideFace, EachFace, MidFace);
			if (MidFace != InsideFace)
			{
				if (MidFace->SolidFaceType() == Face::FaceTypeCylindrical)
				{
					int type = 0, type1 = 0;       //判断面类型
					int norm_dir = 0, norm_dir1 = 0;   //-1=外R，0=内R
					double point[3], point1[3];  //轴中心 点
					double dir[3], dir1[3];    //轴方向
					double box[6], box1[6];    //极点坐标
					double radius, radius1;    //半径 圆锥=最小半径 + 最大半径 /2
					double rad_data, rad_data1;
					double Opoint[3]; Opoint[0] = 0.0; Opoint[1] = 0.0; Opoint[2] = 0.0;
					double distance1, distance2;
					UF_MODL_ask_face_data(EachFace->Tag(), &type, point, dir, box, &radius, &rad_data, &norm_dir);
					UF_MODL_ask_face_data(MidFace->Tag(), &type1, point1, dir1, box1, &radius1, &rad_data1, &norm_dir1);
					if (radius>radius1)
					{
						//UF_DISP_set_highlight(EachFace->Tag(),1);
						SealFace_BossInsideWideCombineHole.push_back(EachFace);
					}
				}
			}

		}

		if (OutsideFace->SolidFaceType() != Face::FaceTypePlanar)//外侧邻面必须是平面
		{
			continue;
		}


		Face*MidFace;
		Get_Next_Face(OutsideFace, EachFace, MidFace);
		if (MidFace == OutsideFace){ continue; }


		if (MidFace->SolidFaceType() == Face::FaceTypeCylindrical)//说明是双侧面无倒角孔候选面11.3***********************************************************问题很大，需要重新做
		{
			int type = 0, type1 = 0;       //判断面类型
			int norm_dir = 0, norm_dir1 = 0;   //-1=外R，0=内R
			double point[3], point1[3];  //轴中心 点
			double dir[3], dir1[3];    //轴方向
			double box[6], box1[6];    //极点坐标
			double radius, radius1;    //半径 圆锥=最小半径 + 最大半径 /2
			double rad_data, rad_data1;
			double Opoint[3]; Opoint[0] = 0.0; Opoint[1] = 0.0; Opoint[2] = 0.0;
			double distance1, distance2;
			UF_MODL_ask_face_data(EachFace->Tag(), &type, point, dir, box, &radius, &rad_data, &norm_dir);
			UF_MODL_ask_face_data(MidFace->Tag(), &type1, point1, dir1, box1, &radius1, &rad_data1, &norm_dir1);
			//UF_VEC3_distance(Opoint,point,&distance1);
			//UF_VEC3_distance(Opoint,point1,&distance2);
			if (norm_dir != 1 && norm_dir1 != 1)
			{
				//if(distance1>distance2)//说明EachFace在外侧
				//{
				if (radius<radius1)
				{
					SealFace_BossOutsideWideCombineHole.push_back(EachFace);
					//UF_DISP_set_highlight(EachFace->Tag(),1);
				}
			}
		}
		else if (MidFace->SolidFaceType() == Face::FaceTypeSurfaceOfRevolution)//说明是多层孔或者中间倒圆角复合孔候选面
		{

			Face *NextFace;
			Get_Next_Face(MidFace, OutsideFace, NextFace);
			if (NextFace == MidFace){ continue; }

			if (NextFace->SolidFaceType() == Face::FaceTypeConical)
			{
				//UF_DISP_set_highlight(EachFace->Tag(),1);
				SealFace_BossManyLayerHole.push_back(EachFace);
			}
			else if (NextFace->SolidFaceType() == Face::FaceTypeCylindrical)
			{
				//UF_DISP_set_highlight(EachFace->Tag(),1);
				SealFace_BossMidCricleCombineHole.push_back(EachFace);
			}
		}
	}

	

	RemoveFaceVectorInFaceVector(SealFace_BossManyLayerHole, AllFaces);
	RemoveFaceVectorInFaceVector(SealFace_BossOutsideWideCombineHole, AllFaces);
	RemoveFaceVectorInFaceVector(SealFace_BossInsideWideCombineHole, AllFaces);
	RemoveFaceVectorInFaceVector(SealFace_BossMidCricleCombineHole, AllFaces);
	for (std::vector<Face*>::size_type i = 0; i != AllFaces.size(); i++)
	{
		LeftSealHole_FaceVector.push_back(AllFaces[i]);
	}

	//MT_delete_progress_bar(&aa);//删除进度条
	//UF_unload_library(library_name);
}

void CreatOtherHoleFeature(std::vector<NXOpen::Face*>&SealFace_otherHole1,
	std::vector<NXOpen::Face*>&SealFace_otherHole2,
	std::vector<NXOpen::Face*>&SealFace_otherHole3,
	std::vector<Other1Hole*>&Feature_otherHole1,
	std::vector<Other2Hole*>&Feature_otherHole2,
	std::vector<Other3Hole*>&Feature_otherHole3)
{

	for (std::vector<Face*>::size_type i = 0; i != SealFace_otherHole1.size(); i++)
	{
		Face*EachFace;
		EachFace = SealFace_otherHole1[i];

		std::vector<Edge*>EachFace_EdgeVector;
		EachFace_EdgeVector = EachFace->GetEdges();

		/*Edge*RightEdge; Edge*WrongEdge;*/
		Face *Face1;
		Face *Face2;


		GetOneAdjacentFace(EachFace_EdgeVector[0], EachFace, Face1);
		GetOneAdjacentFace(EachFace_EdgeVector[1], EachFace, Face2);

		Other1Hole *Feature = new Other1Hole;
		Feature->OuterVector.push_back(Face1);
		Feature->InterVector.push_back(Face2);
		Feature->InWallVector.push_back(EachFace);
		Feature_otherHole1.push_back(Feature);


		//double r1 = 0;
		//double r2 = 0;


		//if (Face1->SolidFaceType() == Face::FaceTypeConical || Face1->SolidFaceType() == Face::FaceTypeCylindrical ||
		//	Face1->SolidFaceType() == Face::FaceTypeSurfaceOfRevolution ||
		//	Face1->SolidFaceType() == Face::FaceTypeParametric || Face1->SolidFaceType() == Face::FaceTypeBlending)
		//{			
		//	get_face_maxRad(Face1, r1);
		//}

		//if (Face2->SolidFaceType() == Face::FaceTypeConical || Face2->SolidFaceType() == Face::FaceTypeCylindrical ||
		//	Face2->SolidFaceType() == Face::FaceTypeSurfaceOfRevolution ||
		//	Face2->SolidFaceType() == Face::FaceTypeParametric || Face2->SolidFaceType() == Face::FaceTypeBlending)
		//{
		//	get_face_maxRad(Face2, r2);
		//}

		//if (r1 == 0 || r2 == 0) { continue; }

		//Other1Hole *Feature = new Other1Hole;

		//if (r1 > r2) //face1 是外
		//{
		//	Feature->OuterVector.push_back(Face1);
		//	Feature->InterVector.push_back(Face2);
		//	Feature->InWallVector.push_back(EachFace);
		//	Feature_otherHole1.push_back(Feature);
		//}

		//else
		//{
		//	Feature->OuterVector.push_back(Face2);
		//	Feature->InterVector.push_back(Face1);
		//	Feature->InWallVector.push_back(EachFace);
		//	Feature_otherHole1.push_back(Feature);
		//}
		
	}

	for (std::vector<Face*>::size_type i = 0; i != SealFace_otherHole2.size(); i++)
	{
		Face*EachFace;
		EachFace = SealFace_otherHole2[i];

		/*Edge*RightEdge; Edge*WrongEdge;
		if (Get_RightAndWrong_Edge_FromCylinder(EachFace, RightEdge, WrongEdge) == 0)
		{
			continue;
		}*/

		std::vector<Edge*>EachFace_EdgeVector;
		EachFace_EdgeVector = EachFace->GetEdges();

		Face *TopFace;
		Face *BottomFace;

		GetOneAdjacentFace(EachFace_EdgeVector[0], EachFace, TopFace);
		GetOneAdjacentFace(EachFace_EdgeVector[1], EachFace, BottomFace);

		Other2Hole *Feature = new Other2Hole;
		Feature->OuterVector.push_back(TopFace);
		Feature->InWallVector.push_back(EachFace);
		Feature->InterVector.push_back(BottomFace);
		Feature_otherHole2.push_back(Feature);
	}

	for (std::vector<Face*>::size_type i = 0; i != SealFace_otherHole3.size(); i++)
	{
		/*uc1601("进入1", 1);*/
		Face*EachFace;
		EachFace = SealFace_otherHole3[i];

		Face *TopFace;

		std::vector<Edge*>EachFace_EdgeVector;
		EachFace_EdgeVector = EachFace->GetEdges();

		if (EachFace_EdgeVector.size() == 2)
		{
			Edge*RightEdge; Edge*WrongEdge;
			if (Get_RightAndWrong_Edge_FromCylinder(EachFace, RightEdge, WrongEdge) == 0)
			{
				continue;
			}
			GetOneAdjacentFace(RightEdge, EachFace, TopFace);

			if (TopFace->SolidFaceType() == Face::FaceTypePlanar)
			{
				Other3Hole *Feature = new Other3Hole;
				Feature->OuterVector.push_back(TopFace);
				Feature->InWallVector.push_back(EachFace);
				Feature_otherHole3.push_back(Feature);
			}
			else
			{
				Face*RightFace;
				Get_Next_Face(TopFace, EachFace, RightFace);
				Other3Hole *Feature = new Other3Hole;
				Feature->OuterVector.push_back(RightFace);
				Feature->InWallVector.push_back(EachFace);
				Feature_otherHole3.push_back(Feature);
			}

		}

		else if (EachFace_EdgeVector.size() > 2 && EachFace_EdgeVector.size() <= 42)
		{
			for (std::vector<Edge*>::size_type i = 0; i != EachFace_EdgeVector.size(); i++)
			{
				if (IsCircleEdgeComplete(EachFace_EdgeVector[i]) == 1)
				{
					/*uc1601("进入if", 1);*/
					GetOneAdjacentFace(EachFace_EdgeVector[i], EachFace, TopFace);

					if (TopFace->SolidFaceType() == Face::FaceTypePlanar)
					{
						Other3Hole *Feature = new Other3Hole;
						Feature->OuterVector.push_back(TopFace);
						Feature->InWallVector.push_back(EachFace);
						Feature_otherHole3.push_back(Feature);
					}
					
					else
					{
						Face*RightFace;
						Get_Next_Face(TopFace, EachFace, RightFace);
						Other3Hole *Feature = new Other3Hole;
						Feature->OuterVector.push_back(RightFace);
						Feature->InWallVector.push_back(EachFace);
						Feature_otherHole3.push_back(Feature);
					}
				}
			}
		}
	}
	/*char message[13];
	UF_UI_open_listing_window();
	UF_UI_write_listing_window("调试模板:\n");

	
	sprintf(message, "%d\n", Feature_otherHole3.size());
	UF_UI_write_listing_window(message);
	sprintf(message, "%d\n", Feature_otherHole2.size());
	UF_UI_write_listing_window(message);
	sprintf(message, "%d\n", Feature_otherHole1.size());
	UF_UI_write_listing_window(message);*/

}

//构建凸台孔特征
void CreateBossHoleFeature(std::vector<NXOpen::Face*>SealFace_BossNormalHole,//凸台通孔
	std::vector<NXOpen::Face*>SealFace_BossOneRightHole,//凸台单侧直角通孔
	std::vector<NXOpen::Face*>SealFace_BossOneCircleHole,//凸台单侧圆角通孔
	std::vector<NXOpen::Face*>SealFace_BossDoubleRightHole,//凸台双侧直角通孔
	std::vector<NXOpen::Face*>SealFace_BossDoubleCircleHole,//凸台双侧圆角通孔
	std::vector<NXOpen::Face*>SealFace_BossOneRightOneCircleHole,//凸台单侧直角单侧圆角通孔
	std::vector<NXOpen::Face*>SealFace_BossNormalBlindHole,//凸台无倒角盲孔);
	std::vector<NXOpen::Face*>SealFace_BossRightBlindHole,//凸台倒斜角盲孔))
	std::vector<NXOpen::Face*>SealFace_BossManyLayerHole,
	std::vector<NXOpen::Face*>SealFace_BossOutsideWideCombineHole,
	std::vector<NXOpen::Face*>SealFace_BossInsideWideCombineHole,
	std::vector<NXOpen::Face*>SealFace_BossMidCricleCombineHole,
	std::vector<BossNormalHole*>&Feature_BossNormalHole,
	std::vector<BossOneRightHole*>&Feature_BossOneRightHole,
	std::vector<BossOneCircleHole*>&Feature_BossOneCircleHole,
	std::vector<BossDoubleRightHole*>&Feature_BossDoubleRightHole,
	std::vector<BossDoubleCircleHole*>&Feature_BossDoubleCircleHole,
	std::vector<BossOneRightOneCircleHole*>&Feature_BossOneRightOneCircleHole,
	std::vector<BossManyLayerHole*>&Feature_BossManyLayerHole,
	std::vector<BossOutsideWideCombineHole*>&Feature_BossOutsideWideCombineHole,
	std::vector<BossInsideWideCombineHole*>&Feature_BossInsideWideCombineHole,
	std::vector<BossMidCricleCombineHole*>&Feature_BossMidCricleCombineHole,
	std::vector<BossNormalBlindHole*>&Feature_BossNormalBlindHole,
	std::vector<BossRightBlindHole*>&Feature_BossRightBlindHole)
{
	//===============================DEFINE PROGRESS Begin===================================================================
	//int num0=SealFace_BossNromalHole.size()+SealFace_BossOneRightHole.size()+SealFace_BossOneCircleHole.size()+SealFace_BossDoubleRightHole.size()+
	//	SealFace_BossDoubleCircleHole.size()+SealFace_BossOneRightOneCircleHole.size()+SealFace_BossNormalBlindHole.size()+SealFace_BossRightBlindHole.size()+
	//	SealFace_BossManyLayerHole.size()+SealFace_BossOutsideWideCombineHole.size()+SealFace_BossInsideWideCombineHole.size()+SealFace_BossMidCricleCombineHole.size()-12;
	//char *library_name = "D:\\ug10\\UGII\\libdisp.dll";
	//typedef void(*create_progress_bar)(int v1, bool v2, long *v3);//定义传参
	//create_progress_bar MT_create_progress_bar = NULL;
	//UF_load_library(library_name, "?MT_create_progress_bar@@YA_NH_NPEAJ@Z", (UF_load_f_p_t *)&MT_create_progress_bar);
	//typedef void(*set_progress_pos)(long *v1, int v2);//定义传参
	//set_progress_pos MT_set_progress_pos = NULL;
	//UF_load_library(library_name, "?MT_set_progress_pos@@YAXPEAJH@Z", (UF_load_f_p_t *)&MT_set_progress_pos);
	//typedef void(*show_progress_bar)(long *v1);//定义传参
	//show_progress_bar MT_show_progress_bar = NULL;
	//UF_load_library(library_name, "?MT_show_progress_bar@@YAXPEAJ@Z", (UF_load_f_p_t *)&MT_show_progress_bar);
	//typedef void(*set_progress_range)(long *v1, int v2, int v3);//定义传参
	//set_progress_range MT_set_progress_range = NULL;
	//UF_load_library(library_name, "?MT_set_progress_range@@YAXPEAJHH@Z", (UF_load_f_p_t *)&MT_set_progress_range);
	//typedef __int64(*ask_progress_cue_context)(void);//定义传参
	//ask_progress_cue_context MT_ask_progress_cue_context = NULL;
	//UF_load_library(library_name, "?MT_ask_progress_cue_context@@YAHXZ", (UF_load_f_p_t *)&MT_ask_progress_cue_context);
	//typedef __int64(*delete_progress_bar)(long *v1);//定义传参
	//delete_progress_bar MT_delete_progress_bar = NULL;
	//UF_load_library(library_name, "?MT_delete_progress_bar@@YAXPEAJ@Z", (UF_load_f_p_t *)&MT_delete_progress_bar);
	//typedef __int64(*set_progress_text)(long *v1, char *v2, bool v3);//定义传参
	//set_progress_text MT_set_progress_text = NULL;
	//UF_load_library(library_name, "?MT_set_progress_text@@YAXPEAJPEAD_N@Z", (UF_load_f_p_t *)&MT_set_progress_text);
	//if (MT_ask_progress_cue_context == NULL || MT_create_progress_bar == NULL || MT_show_progress_bar == NULL
	//	|| MT_set_progress_text == NULL || MT_set_progress_range == NULL || MT_set_progress_pos == NULL
	//	|| MT_delete_progress_bar == NULL)
	//{
	//	uc1601("进度条报错提示", 1);
	//	return;
	//}
	//__int64 cc = MT_ask_progress_cue_context();
	//long aa = 0;
	//MT_create_progress_bar(cc, true, &aa);//true和false控制是否显示百分比数字
	//MT_show_progress_bar(&aa);
	//MT_set_progress_text(&aa, "Loading", true);//此处用中文好像不显示

	//MT_set_progress_range(&aa, 0, num0);
	//int NowNum=0;
	//===============================DEFINE PROGRESS END===================================================================
	//凸台通孔 test ok
	for (std::vector<Face*>::size_type i = 0; i != SealFace_BossNormalHole.size(); i++)
	{
		/*MT_set_progress_pos(&aa, NowNum++);
		UF_UI_set_status("孔特征");*/
		Face*EachFace;
		EachFace = SealFace_BossNormalHole[i];
		Edge*RightEdge; Edge*WrongEdge;
		if (Get_RightAndWrong_Edge_FromCylinder(EachFace, RightEdge, WrongEdge) == 0)
		{
			continue;
		}

		Face *TopFace;
		Face *BottomFace;
		GetOneAdjacentFace(RightEdge, EachFace, TopFace);
		GetOneAdjacentFace(WrongEdge, EachFace, BottomFace);

		BossNormalHole *Feature = new BossNormalHole;
		Feature->TopFaceVector.push_back(TopFace);
		Feature->InWallVector.push_back(EachFace);
		Feature->BottomFaceVector.push_back(BottomFace);
		Feature_BossNormalHole.push_back(Feature);

	}

	//凸台单侧直角通孔 test ok
	for (std::vector<Face*>::size_type i = 0; i != SealFace_BossOneRightHole.size(); i++)
	{

		//MT_set_progress_pos(&aa, NowNum++);
		Face*EachFace;
		EachFace = SealFace_BossOneRightHole[i];
		Edge*RightEdge; Edge*WrongEdge;
		if (Get_RightAndWrong_Edge_FromCylinder(EachFace, RightEdge, WrongEdge) == 0)
		{
			continue;
		}
		Face *TopFace;
		Face *RightFace;
		Face *BottomFace;
		GetOneAdjacentFace(RightEdge, EachFace, RightFace);
		GetOneAdjacentFace(WrongEdge, EachFace, BottomFace);
		Get_Next_Face(RightFace, EachFace, TopFace);
		if (TopFace == RightFace)
		{
			continue;
		}

		BossOneRightHole *Feature = new BossOneRightHole;
		Feature->TopFaceVector.push_back(TopFace);
		Feature->RightVector.push_back(RightFace);
		Feature->InWallVector.push_back(EachFace);
		Feature->BottomFaceVector.push_back(BottomFace);
		Feature_BossOneRightHole.push_back(Feature);

	}

	//凸台双侧斜角通孔
	for (std::vector<Face*>::size_type i = 0; i != SealFace_BossDoubleRightHole.size(); i++)
	{

		//MT_set_progress_pos(&aa, NowNum++);
		Face*EachFace;
		EachFace = SealFace_BossDoubleRightHole[i];
		Edge*RightEdge; Edge*WrongEdge;
		if (Get_RightAndWrong_Edge_FromCylinder(EachFace, RightEdge, WrongEdge) == 0)
		{
			continue;
		}
		Face *TopFace;
		Face *TopRightFace;
		Face *BottomRightFace;
		Face *BottomFace;
		GetOneAdjacentFace(RightEdge, EachFace, TopRightFace);
		GetOneAdjacentFace(WrongEdge, EachFace, BottomRightFace);
		Get_Next_Face(TopRightFace, EachFace, TopFace);
		if (TopFace == TopRightFace){ continue; }
		Get_Next_Face(BottomRightFace, EachFace, BottomFace);
		if (BottomFace == BottomRightFace){ continue; }

		BossDoubleRightHole *Feature = new BossDoubleRightHole;
		Feature->TopFaceVector.push_back(TopFace);
		Feature->TopRightVector.push_back(TopRightFace);
		Feature->InWallVector.push_back(EachFace);
		Feature->BottomRightVector.push_back(BottomRightFace);
		Feature->BottomFaceVector.push_back(BottomFace);
		Feature_BossDoubleRightHole.push_back(Feature);
	}

	//凸台双侧圆角通孔
	for (std::vector<Face*>::size_type i = 0; i != SealFace_BossDoubleCircleHole.size(); i++)
	{

		//MT_set_progress_pos(&aa, NowNum++);
		Face*EachFace;
		EachFace = SealFace_BossDoubleCircleHole[i];
		Edge*RightEdge; Edge*WrongEdge;
		if (Get_RightAndWrong_Edge_FromCylinder(EachFace, RightEdge, WrongEdge) == 0)
		{
			continue;
		}
		Face *TopFace;
		Face *TopCircleFace;
		Face *BottomCircleFace;
		Face *BottomFace;
		GetOneAdjacentFace(RightEdge, EachFace, TopCircleFace);
		GetOneAdjacentFace(WrongEdge, EachFace, BottomCircleFace);
		Get_Next_Face(TopCircleFace, EachFace, TopFace);
		if (TopFace == TopCircleFace){ continue; }
		Get_Next_Face(BottomCircleFace, EachFace, BottomFace);
		if (BottomFace == BottomCircleFace){ continue; }

		BossDoubleCircleHole *Feature = new BossDoubleCircleHole;
		Feature->TopFaceVector.push_back(TopFace);
		Feature->TopCircleVector.push_back(TopCircleFace);
		Feature->InWallVector.push_back(EachFace);
		Feature->BottomCircleVector.push_back(BottomCircleFace);
		Feature->BottomFaceVector.push_back(BottomFace);
		Feature_BossDoubleCircleHole.push_back(Feature);
	}

	//凸台单侧圆角单侧直角通孔
	for (std::vector<Face*>::size_type i = 0; i != SealFace_BossOneRightOneCircleHole.size(); i++)
	{

		//MT_set_progress_pos(&aa, NowNum++);
		Face*EachFace;
		EachFace = SealFace_BossOneRightOneCircleHole[i];
		Edge*RightEdge; Edge*WrongEdge;
		if (Get_RightAndWrong_Edge_FromCylinder(EachFace, RightEdge, WrongEdge) == 0)
		{
			continue;
		}
		Face *TopFace;
		Face *TopRightFace;
		Face *BottomCircleFace;
		Face *BottomFace;
		GetOneAdjacentFace(RightEdge, EachFace, TopRightFace);
		GetOneAdjacentFace(WrongEdge, EachFace, BottomCircleFace);
		Get_Next_Face(TopRightFace, EachFace, TopFace);
		if (TopFace == TopRightFace){ continue; }
		Get_Next_Face(BottomCircleFace, EachFace, BottomFace);
		if (BottomFace == BottomCircleFace){ continue; }


		BossOneRightOneCircleHole *Feature = new BossOneRightOneCircleHole;
		Feature->TopFaceVector.push_back(TopFace);
		Feature->RightVector.push_back(TopRightFace);
		Feature->InWallVector.push_back(EachFace);
		Feature->CircleVector.push_back(BottomCircleFace);
		Feature->BottomFaceVector.push_back(BottomFace);
		Feature_BossOneRightOneCircleHole.push_back(Feature);
	}

	//凸台多层通孔
	for (std::vector<Face*>::size_type i = 0; i != SealFace_BossManyLayerHole.size(); i++)
	{

		//MT_set_progress_pos(&aa, NowNum++);

		Face*EachFace;
		EachFace = SealFace_BossManyLayerHole[i];
		Edge*RightEdge; Edge*WrongEdge;
		if (Get_RightAndWrong_Edge_FromCylinder(EachFace, RightEdge, WrongEdge) == 0)
		{
			continue;
		}
		Face *TopFace;
		Face *RightFace;
		Face *CircleFace;
		Face *PlanerFace;
		Face *BottomFace;
		GetOneAdjacentFace(RightEdge, EachFace, PlanerFace);
		GetOneAdjacentFace(WrongEdge, EachFace, BottomFace);
		Get_Next_Face(PlanerFace, EachFace, CircleFace);
		if (PlanerFace == CircleFace){ continue; }
		Get_Next_Face(CircleFace, PlanerFace, RightFace);
		if (CircleFace == RightFace){ continue; }
		Get_Next_Face(RightFace, CircleFace, TopFace);
		if (RightFace == TopFace){ continue; }

		BossManyLayerHole *Feature = new BossManyLayerHole;
		Feature->TopFaceVector.push_back(TopFace);
		Feature->PlanerVector.push_back(PlanerFace);
		Feature->RightVector.push_back(RightFace);
		Feature->InWallVector.push_back(EachFace);
		Feature->CircleVector.push_back(CircleFace);
		Feature->BottomFaceVector.push_back(BottomFace);
		Feature_BossManyLayerHole.push_back(Feature);
	}

	//凸台外宽内窄复合通孔
	for (std::vector<Face*>::size_type i = 0; i != SealFace_BossOutsideWideCombineHole.size(); i++)
	{

		//MT_set_progress_pos(&aa, NowNum++);

		Face*EachFace;
		EachFace = SealFace_BossOutsideWideCombineHole[i];
		Edge*RightEdge; Edge*WrongEdge;
		if (Get_RightAndWrong_Edge_FromCylinder(EachFace, RightEdge, WrongEdge) == 0)
		{
			continue;
		}
		Face *TopFace;
		Face *TopWall;
		Face *PlanerFace;
		Face *BottomFace;
		GetOneAdjacentFace(RightEdge, EachFace, PlanerFace);
		GetOneAdjacentFace(WrongEdge, EachFace, BottomFace);
		Get_Next_Face(PlanerFace, EachFace, TopWall);
		if (PlanerFace == TopWall){ continue; }
		Get_Next_Face(TopWall, PlanerFace, TopFace);
		if (TopFace == TopWall){ continue; }

		BossOutsideWideCombineHole *Feature = new BossOutsideWideCombineHole;
		Feature->TopFaceVector.push_back(TopFace);
		Feature->PlanerVector.push_back(PlanerFace);
		Feature->BottomWallVector.push_back(EachFace);
		Feature->TopWallVector.push_back(TopWall);
		Feature->BottomFaceVector.push_back(BottomFace);
		Feature_BossOutsideWideCombineHole.push_back(Feature);
	}

	//凸台内宽外窄复合通孔  ////////这两种孔的区分问题太大，回头再做11.2*******************************************************************************************************************
	for (std::vector<Face*>::size_type i = 0; i != SealFace_BossInsideWideCombineHole.size(); i++)
	{

		//MT_set_progress_pos(&aa, NowNum++);

		Face*EachFace;
		EachFace = SealFace_BossInsideWideCombineHole[i];
		Edge*RightEdge; Edge*WrongEdge;
		if (Get_RightAndWrong_Edge_FromCylinder(EachFace, WrongEdge, RightEdge) == 0)//唯一的内外相反的
		{
			continue;
		}
		Face *TopFace;
		Face *TopWall;
		Face *PlanerFace;
		Face *BottomFace;
		GetOneAdjacentFace(RightEdge, EachFace, PlanerFace);
		GetOneAdjacentFace(WrongEdge, EachFace, BottomFace);
		Get_Next_Face(PlanerFace, EachFace, TopWall);
		if (PlanerFace == TopWall){ continue; }
		Get_Next_Face(TopWall, PlanerFace, TopFace);
		if (TopFace == TopWall){ continue; }

		BossInsideWideCombineHole *Feature = new BossInsideWideCombineHole;
		Feature->TopFaceVector.push_back(TopFace);
		Feature->PlanerVector.push_back(PlanerFace);
		Feature->BottomWallVector.push_back(EachFace);
		Feature->TopWallVector.push_back(TopWall);
		Feature->BottomFaceVector.push_back(BottomFace);
		Feature_BossInsideWideCombineHole.push_back(Feature);
	}

	//凸台中圆角复合通孔
	for (std::vector<Face*>::size_type i = 0; i != SealFace_BossMidCricleCombineHole.size(); i++)
	{
		//MT_set_progress_pos(&aa, NowNum++);

		Face*EachFace;
		EachFace = SealFace_BossMidCricleCombineHole[i];
		Edge*RightEdge; Edge*WrongEdge;
		if (Get_RightAndWrong_Edge_FromCylinder(EachFace, RightEdge, WrongEdge) == 0)
		{
			continue;
		}
		Face *TopFace;
		Face *TopWall;
		Face *PlanerFace;
		Face *CircleFace;
		Face *BottomFace;
		GetOneAdjacentFace(RightEdge, EachFace, PlanerFace);
		GetOneAdjacentFace(WrongEdge, EachFace, BottomFace);
		Get_Next_Face(PlanerFace, EachFace, CircleFace);
		if (PlanerFace == CircleFace){ continue; }
		Get_Next_Face(CircleFace, PlanerFace, TopWall);
		if (CircleFace == TopWall){ continue; }
		Get_Next_Face(TopWall, CircleFace, TopFace);
		if (TopFace == TopWall){ continue; }

		BossMidCricleCombineHole *Feature = new BossMidCricleCombineHole;
		Feature->TopFaceVector.push_back(TopFace);
		Feature->PlanerVector.push_back(PlanerFace);
		Feature->BottomWallVector.push_back(EachFace);
		Feature->CircleVector.push_back(CircleFace);
		Feature->TopWallVector.push_back(TopWall);
		Feature->BottomFaceVector.push_back(BottomFace);
		Feature_BossMidCricleCombineHole.push_back(Feature);
	}

	//凸台无倒角盲孔
	for (std::vector<Face*>::size_type i = 0; i != SealFace_BossNormalBlindHole.size(); i++)
	{

		//MT_set_progress_pos(&aa, NowNum++);
		Face*EachFace;
		EachFace = SealFace_BossNormalBlindHole[i];
		Edge*RightEdge; Edge*WrongEdge;
		if (Get_RightAndWrong_Edge_FromCylinder(EachFace, RightEdge, WrongEdge) == 0)
		{
			continue;
		}
		Face *TopFace;
		Face *BottomFace;
		GetOneAdjacentFace(RightEdge, EachFace, TopFace);
		GetOneAdjacentFace(WrongEdge, EachFace, BottomFace);

		BossNormalBlindHole *Feature = new BossNormalBlindHole;
		Feature->TopFaceVector.push_back(TopFace);
		Feature->InWallVector.push_back(EachFace);
		Feature->BottomFaceVector.push_back(BottomFace);
		Feature_BossNormalBlindHole.push_back(Feature);
	}

	//凸台倒斜角盲孔
	for (std::vector<Face*>::size_type i = 0; i != SealFace_BossRightBlindHole.size(); i++)
	{

		//MT_set_progress_pos(&aa, NowNum++);

		Face*EachFace;
		EachFace = SealFace_BossRightBlindHole[i];
		Edge*RightEdge; Edge*WrongEdge;
		if (Get_RightAndWrong_Edge_FromCylinder(EachFace, RightEdge, WrongEdge) == 0)
		{
			continue;
		}
		Face *TopFace;
		Face *RightFace;
		Face *BottomFace;
		GetOneAdjacentFace(RightEdge, EachFace, RightFace);
		GetOneAdjacentFace(WrongEdge, EachFace, BottomFace);
		Get_Next_Face(RightFace, EachFace, TopFace);
		if (RightFace == TopFace){ continue; }

		BossRightBlindHole *Feature = new BossRightBlindHole;
		Feature->TopFaceVector.push_back(TopFace);
		Feature->RightVector.push_back(RightFace);
		Feature->InWallVector.push_back(EachFace);
		Feature->BottomFaceVector.push_back(BottomFace);
		Feature_BossRightBlindHole.push_back(Feature);
	}


	//MT_delete_progress_bar(&aa);//删除进度条
	//UF_unload_library(library_name);
}

//环形槽种子面
void CircularGrooveRecognition(std::vector<NXOpen::Face*>AllFaces, Face *Begin_Face, NXOpen::Part*workPart, std::vector<NXOpen::Face*>&SealFace_CircularGroove0, std::vector<NXOpen::Face*>&SealFace_CircularGroove1, Face *_ApproachFace)
{
	//===============================DEFINE PROGRESS Begin===================================================================
	//char *library_name = "D:\\ug10\\UGII\\libdisp.dll";
	//typedef void(*create_progress_bar)(int v1, bool v2, long *v3);//定义传参
	//create_progress_bar MT_create_progress_bar = NULL;
	//UF_load_library(library_name, "?MT_create_progress_bar@@YA_NH_NPEAJ@Z", (UF_load_f_p_t *)&MT_create_progress_bar);
	//typedef void(*set_progress_pos)(long *v1, int v2);//定义传参
	//set_progress_pos MT_set_progress_pos = NULL;
	//UF_load_library(library_name, "?MT_set_progress_pos@@YAXPEAJH@Z", (UF_load_f_p_t *)&MT_set_progress_pos);
	//typedef void(*show_progress_bar)(long *v1);//定义传参
	//show_progress_bar MT_show_progress_bar = NULL;
	//UF_load_library(library_name, "?MT_show_progress_bar@@YAXPEAJ@Z", (UF_load_f_p_t *)&MT_show_progress_bar);
	//typedef void(*set_progress_range)(long *v1, int v2, int v3);//定义传参
	//set_progress_range MT_set_progress_range = NULL;
	//UF_load_library(library_name, "?MT_set_progress_range@@YAXPEAJHH@Z", (UF_load_f_p_t *)&MT_set_progress_range);
	//typedef __int64(*ask_progress_cue_context)(void);//定义传参
	//ask_progress_cue_context MT_ask_progress_cue_context = NULL;
	//UF_load_library(library_name, "?MT_ask_progress_cue_context@@YAHXZ", (UF_load_f_p_t *)&MT_ask_progress_cue_context);
	//typedef __int64(*delete_progress_bar)(long *v1);//定义传参
	//delete_progress_bar MT_delete_progress_bar = NULL;
	//UF_load_library(library_name, "?MT_delete_progress_bar@@YAXPEAJ@Z", (UF_load_f_p_t *)&MT_delete_progress_bar);
	//typedef __int64(*set_progress_text)(long *v1, char *v2, bool v3);//定义传参
	//set_progress_text MT_set_progress_text = NULL;
	//UF_load_library(library_name, "?MT_set_progress_text@@YAXPEAJPEAD_N@Z", (UF_load_f_p_t *)&MT_set_progress_text);
	//if (MT_ask_progress_cue_context == NULL || MT_create_progress_bar == NULL || MT_show_progress_bar == NULL
	//	|| MT_set_progress_text == NULL || MT_set_progress_range == NULL || MT_set_progress_pos == NULL
	//	|| MT_delete_progress_bar == NULL)
	//{
	//	uc1601("进度条报错提示", 1);
	//	return;
	//}

	//__int64 cc = MT_ask_progress_cue_context();
	//long aa = 0;
	//MT_create_progress_bar(cc, true, &aa);//true和false控制是否显示百分比数字
	//MT_show_progress_bar(&aa);
	//MT_set_progress_text(&aa, "Loading", true);//此处用中文好像不显示

	//int num0=AllFaces.size()-1;
	//MT_set_progress_range(&aa, 0, num0);
	//int NowNum=0;
	//===============================DEFINE PROGRESS END===================================================================
	Vector3d _Approach_Normal;
	get_MainNormal_fr_plane(Begin_Face, _Approach_Normal);
	for (std::vector<Face*>::size_type i = 0; i != AllFaces.size(); i++)
	{
		/*MT_set_progress_pos(&aa, NowNum++);*/
		UF_UI_set_status("环形槽特征识别");
		Face * EachFace = AllFaces[i];

		if (EachFace->SolidFaceType() == Face::FaceTypeCylindrical || EachFace->SolidFaceType() == Face::FaceTypeConical
			|| EachFace->SolidFaceType() == Face::FaceTypeSurfaceOfRevolution)
		{

			int type = 0;       //判断面类型
			int norm_dir = 0;
			double point[3];  //轴中心 点
			double dir[3];    //轴方向
			double box[6];    //极点坐标
			double radius;    //半径 圆锥=最小半径 + 最大半径 /2
			double rad_data;

			UF_MODL_ask_face_data(EachFace->Tag(), &type, point, dir, box, &radius, &rad_data, &norm_dir);

			if (norm_dir == +1)
			{
				std::vector<Edge*>EachFaceEdges;
				EachFaceEdges = EachFace->GetEdges();
				for (std::vector<Edge*>::size_type j = 0; j != EachFaceEdges.size(); j++)
				{
					Edge *EachEdge;
					EachEdge = EachFaceEdges[j];
					if (EachEdge->SolidEdgeType() == Edge::EdgeTypeCircular)
					{
						double EdgeLength = EachEdge->GetLength();
						if (EdgeLength>500)
						{
							double area = calcArea(workPart, EachFace);
							if (area > 5000)
							{
								if (EachFace->SolidFaceType() == Face::FaceTypeSurfaceOfRevolution)
								{
									int num = Get_FullCircle_Num(EachFace, _Approach_Normal);
									if (num < 1)
									{
										SealFace_CircularGroove1.push_back(EachFace);
										break;
									}
								}
								else
								{
									SealFace_CircularGroove1.push_back(EachFace);
									break;
								}
							}
						}
					}
				}
			}
			else if (norm_dir == -1)
			{
				std::vector<Edge*>EachFaceEdges;
				EachFaceEdges = EachFace->GetEdges();
				for (std::vector<Edge*>::size_type j = 0; j != EachFaceEdges.size(); j++)
				{
					Edge *EachEdge;
					EachEdge = EachFaceEdges[j];
					if (EachEdge->SolidEdgeType() == Edge::EdgeTypeCircular)
					{
						double EdgeLength = EachEdge->GetLength();
						if (EdgeLength>500)
						{
							double area = calcArea(workPart, EachFace);
							if (area > 5000)
							{
								if (EachFace->SolidFaceType() == Face::FaceTypeSurfaceOfRevolution)
								{
									int num = Get_FullCircle_Num(EachFace, _Approach_Normal);
									if (num < 1)
									{
										SealFace_CircularGroove0.push_back(EachFace);
										break;
									}
								}
								else
								{
									SealFace_CircularGroove0.push_back(EachFace);
									break;
								}
							}
						}
					}
				}
			}
		}
	}

	//MT_delete_progress_bar(&aa);//删除进度条
	//UF_unload_library(library_name);

}

void CreateCircularGrooveFeature(Face *Begin_Face, std::vector<NXOpen::Face*>SealFace_CircularGroove0, std::vector<NXOpen::Face*>SealFace_CircularGroove1, std::vector<CircularGroove*>&Feature_CircularGroove0, std::vector<CircularGroove*>&Feature_CircularGroove1)
{
	//===============================DEFINE PROGRESS Begin===================================================================
	//char *library_name = "D:\\ug10\\UGII\\libdisp.dll";
	//typedef void(*create_progress_bar)(int v1, bool v2, long *v3);//定义传参
	//create_progress_bar MT_create_progress_bar = NULL;
	//UF_load_library(library_name, "?MT_create_progress_bar@@YA_NH_NPEAJ@Z", (UF_load_f_p_t *)&MT_create_progress_bar);
	//typedef void(*set_progress_pos)(long *v1, int v2);//定义传参
	//set_progress_pos MT_set_progress_pos = NULL;
	//UF_load_library(library_name, "?MT_set_progress_pos@@YAXPEAJH@Z", (UF_load_f_p_t *)&MT_set_progress_pos);
	//typedef void(*show_progress_bar)(long *v1);//定义传参
	//show_progress_bar MT_show_progress_bar = NULL;
	//UF_load_library(library_name, "?MT_show_progress_bar@@YAXPEAJ@Z", (UF_load_f_p_t *)&MT_show_progress_bar);
	//typedef void(*set_progress_range)(long *v1, int v2, int v3);//定义传参
	//set_progress_range MT_set_progress_range = NULL;
	//UF_load_library(library_name, "?MT_set_progress_range@@YAXPEAJHH@Z", (UF_load_f_p_t *)&MT_set_progress_range);
	//typedef __int64(*ask_progress_cue_context)(void);//定义传参
	//ask_progress_cue_context MT_ask_progress_cue_context = NULL;
	//UF_load_library(library_name, "?MT_ask_progress_cue_context@@YAHXZ", (UF_load_f_p_t *)&MT_ask_progress_cue_context);
	//typedef __int64(*delete_progress_bar)(long *v1);//定义传参
	//delete_progress_bar MT_delete_progress_bar = NULL;
	//UF_load_library(library_name, "?MT_delete_progress_bar@@YAXPEAJ@Z", (UF_load_f_p_t *)&MT_delete_progress_bar);
	//typedef __int64(*set_progress_text)(long *v1, char *v2, bool v3);//定义传参
	//set_progress_text MT_set_progress_text = NULL;
	//UF_load_library(library_name, "?MT_set_progress_text@@YAXPEAJPEAD_N@Z", (UF_load_f_p_t *)&MT_set_progress_text);
	//if (MT_ask_progress_cue_context == NULL || MT_create_progress_bar == NULL || MT_show_progress_bar == NULL
	//	|| MT_set_progress_text == NULL || MT_set_progress_range == NULL || MT_set_progress_pos == NULL
	//	|| MT_delete_progress_bar == NULL)
	//{
	//	uc1601("进度条报错提示", 1);
	//	return;
	//}
	//__int64 cc = MT_ask_progress_cue_context();
	//long aa = 0;
	//MT_create_progress_bar(cc, true, &aa);//true和false控制是否显示百分比数字
	//MT_show_progress_bar(&aa);
	//MT_set_progress_text(&aa, "Loading", true);//此处用中文好像不显示
	//int num0=SealFace_CircularGroove0.size()+SealFace_CircularGroove1.size();
	//MT_set_progress_range(&aa, 0, num0);

	//==============================DEFINE PROGRESS END=================================================================
	Vector3d _Approach_Normal;
	get_MainNormal_fr_plane(Begin_Face, _Approach_Normal);
	for (std::vector<Face*>::size_type i = 0; i != SealFace_CircularGroove0.size(); i++)
	{
		Face * EachFace = SealFace_CircularGroove0[i];

		CircularGroove* Feature = new CircularGroove;
		Feature->TopFaceVector.push_back(EachFace);

		std::vector<Face*>EachAdFaces;
		get_Adjacent_Faces(EachFace, EachAdFaces);

		bool IsRightFlag = 1;
		for (std::vector<Face*>::size_type j = 0; j != EachAdFaces.size(); j++)
		{
			Face *OtherFace;
			OtherFace = EachAdFaces[j];

			/*MT_set_progress_pos(&aa, i);*/
			UF_UI_set_status("环形槽特征");
			if (OtherFace->SolidFaceType() == Face::FaceTypePlanar)
			{
				IsRightFlag = 0;
				break;
			}
			else if (OtherFace->SolidFaceType() == Face::FaceTypeConical ||
				OtherFace->SolidFaceType() == Face::FaceTypeCylindrical)
			{
				int num = Get_FullCircle_Num(OtherFace, _Approach_Normal);
				if (num > 1)
				{
					std::vector<Edge*>CorEdges;
					GetEdge_From_TwoFaces(EachFace, OtherFace, CorEdges);

					double Angle;
					get_FaceAngle(EachFace, OtherFace, CorEdges[0], Angle);
					Angle = Angle * 180 / PI;
					if (Angle>180)
					{
						IsRightFlag = 0;
						break;
					}
					else
					{
						Feature->BottomCornerFaceVector.push_back(OtherFace);
					}
				}
				else if (Is_Face_in_lpFace(OtherFace, SealFace_CircularGroove1) == -1)
				{
					Feature->LimitFaceVector.push_back(OtherFace);
				}
			}
			else if (OtherFace->SolidFaceType() == Face::FaceTypeSurfaceOfRevolution)
			{
				int num = Get_FullCircle_Num(OtherFace, _Approach_Normal);
				if (num > 0)
				{
					std::vector<Edge*>CorEdges;
					GetEdge_From_TwoFaces(EachFace, OtherFace, CorEdges);

					double Angle;
					get_FaceAngle(EachFace, OtherFace, CorEdges[0], Angle);
					Angle = Angle * 180 / PI;
					if (Angle>180)
					{
						IsRightFlag = 0;
						break;
					}
					else
					{
						Feature->BottomCornerFaceVector.push_back(OtherFace);
					}
				}
				else if (Is_Face_in_lpFace(OtherFace, SealFace_CircularGroove1) == -1)
				{
					Feature->LimitFaceVector.push_back(OtherFace);
				}
			}
			else if (OtherFace->SolidFaceType() == Face::FaceTypeBlending)
			{
				Feature->LimitFaceVector.push_back(OtherFace);
			}
		}
		if (IsRightFlag)
		{
			Feature_CircularGroove0.push_back(Feature);
		}
	}

	/*num0=SealFace_CircularGroove0.size()-1;*/

	for (std::vector<Face*>::size_type i = 0; i != SealFace_CircularGroove1.size(); i++)
	{
		Face * EachFace = SealFace_CircularGroove1[i];

		CircularGroove* Feature = new CircularGroove;
		Feature->TopFaceVector.push_back(EachFace);

		std::vector<Face*>EachAdFaces;
		get_Adjacent_Faces(EachFace, EachAdFaces);

		bool IsRightFlag = 1;
		for (std::vector<Face*>::size_type j = 0; j != EachAdFaces.size(); j++)
		{
			Face *OtherFace;
			OtherFace = EachAdFaces[j];

			/*MT_set_progress_pos(&aa, i);*/
			UF_UI_set_status("环形槽特征");
			if (OtherFace->SolidFaceType() == Face::FaceTypePlanar)
			{
				IsRightFlag = 0;
				break;
			}
			else if (OtherFace->SolidFaceType() == Face::FaceTypeConical ||
				OtherFace->SolidFaceType() == Face::FaceTypeCylindrical)
			{
				int num = Get_FullCircle_Num(OtherFace, _Approach_Normal);
				if (num > 1)
				{
					std::vector<Edge*>CorEdges;
					GetEdge_From_TwoFaces(EachFace, OtherFace, CorEdges);

					double Angle;
					get_FaceAngle(EachFace, OtherFace, CorEdges[0], Angle);
					Angle = Angle * 180 / PI;
					if (Angle>180)
					{
						IsRightFlag = 0;
						break;
					}
					else
					{
						Feature->BottomCornerFaceVector.push_back(OtherFace);
					}
				}
				else if (Is_Face_in_lpFace(OtherFace, SealFace_CircularGroove1) == -1)
				{
					Feature->LimitFaceVector.push_back(OtherFace);
				}
			}
			else if (OtherFace->SolidFaceType() == Face::FaceTypeSurfaceOfRevolution)
			{
				int num = Get_FullCircle_Num(OtherFace, _Approach_Normal);
				if (num > 0)
				{
					std::vector<Edge*>CorEdges;
					GetEdge_From_TwoFaces(EachFace, OtherFace, CorEdges);

					double Angle;
					get_FaceAngle(EachFace, OtherFace, CorEdges[0], Angle);
					Angle = Angle * 180 / PI;
					if (Angle>180)
					{
						IsRightFlag = 0;
						break;
					}
					else
					{
						Feature->BottomCornerFaceVector.push_back(OtherFace);
					}
				}
				else if (Is_Face_in_lpFace(OtherFace, SealFace_CircularGroove1) == -1)
				{
					Feature->LimitFaceVector.push_back(OtherFace);
				}
			}
			else if (OtherFace->SolidFaceType() == Face::FaceTypeBlending)
			{
				Feature->LimitFaceVector.push_back(OtherFace);
			}
		}

		if (IsRightFlag)
		{
			Feature_CircularGroove1.push_back(Feature);
		}
	}
	//MT_delete_progress_bar(&aa);//删除进度条
	//UF_unload_library(library_name);

}
void SubsidenceGrooveRecognition(std::vector<NXOpen::Face*>AllFaces, Face* BottomPlaneFace, Face* TopPlaneFace,
	std::vector<Face*> ParallelPlaneFace, std::vector<NXOpen::Face*>&SealFace_SubsidenceGroove, std::vector<NXOpen::Face*>&SealFace_HookFaceRib
	)
{
	std::vector<Face*>CylinderConicalRevolution_FaceVector;
	std::vector<Face*>SeedFace;
	CylinderConicalRevolution_FaceVector.clear(); SeedFace.clear();
	for (std::vector<Face*>::size_type i = 0; i != AllFaces.size(); i++)
	{
		/*MT_set_progress_pos(&aa, NowNum++);*/
		UF_UI_set_status("槽筋特征识别");
		Face* EachFace = AllFaces[i];
		if (EachFace->SolidFaceType() == Face::FaceTypeCylindrical || EachFace->SolidFaceType() == Face::FaceTypeConical)
		{
			//筛选出圆柱面圆锥面
			bool Flag = true;
			int type = 0;       //判断面类型
			int norm_dir = 0;   //外R1，内R-1
			double point[3];  //轴中心 点
			double dir[3];    //轴方向
			double box[6];    //极点坐标
			double radius;    //半径 圆锥=最小半径 + 最大半径 /2
			double rad_data;
			UF_MODL_ask_face_data(EachFace->Tag(), &type, point, dir, box, &radius, &rad_data, &norm_dir); // 分析面
			std::vector<Edge*>EachFace_EdgeVector;
			EachFace_EdgeVector = EachFace->GetEdges();
			for (std::vector<Edge*>::size_type j = 0; j != EachFace_EdgeVector.size(); j++)
			{
				double Length = EachFace_EdgeVector[j]->GetLength();
				if (Length>300)
				{
					Flag = false;
					break;
				}
			}

			if (radius>200 && norm_dir == 1 && Flag)
			{
				uf_list_p_t edge_list;
				UF_MODL_ask_face_edges(EachFace->Tag(), &edge_list);

				//获取链表的数量
				int count;
				UF_MODL_ask_list_count(edge_list, &count);

				for (int j = 0; j < count; j++)
				{
					//获取链表里的tag
					tag_t EdgeTag = NULL_TAG;
					UF_MODL_ask_list_item(edge_list, j, &EdgeTag);
					//获取边的光顺性
					logical is_smooth;
					UF_MODL_ask_edge_smoothness(EdgeTag, 0, &is_smooth);

					if (is_smooth == false)
					{
						//边找?
						uf_list_p_t face_list;
						UF_MODL_ask_edge_faces(EdgeTag, &face_list);

						//获得链表数量
						int face_count;
						UF_MODL_ask_list_count(face_list, &face_count);
						for (int k = 0; k < face_count; k++)
						{
							//获取链表?的tag
							tag_t FaceTag = NULL_TAG;
							UF_MODL_ask_list_item(face_list, k, &FaceTag);

							if (EachFace->Tag() != FaceTag)
							{
								NXObjectManager ObjectManager;
								TaggedObject* pTaggedObject = ObjectManager.Get(FaceTag);
								Face* pFace = dynamic_cast<Face*>(pTaggedObject);
								if (pFace->SolidFaceType() == Face::FaceTypeParametric)
								{
									SealFace_HookFaceRib.push_back(EachFace);
									RemoveDplicateFace(SealFace_HookFaceRib);
								}
								else if (pFace->SolidFaceType() == Face::FaceTypeSurfaceOfRevolution)//这是主轴回转筋 并不准确
								{
									double Rad;
									get_face_maxRad(pFace, Rad);
									if (Rad<10)
									{
										//UF_OBJ_set_color(EachFace->Tag(),186);
										SealFace_HookFaceRib.push_back(EachFace);
										RemoveDplicateFace(SealFace_HookFaceRib);
									}
								}
								else if (pFace->SolidFaceType() == Face::FaceTypePlanar)
								{
									SeedFace.push_back(EachFace);
									RemoveDplicateFace(SeedFace);
								}
							}
						}
					}

					else
					{
						//边找?
						uf_list_p_t face_list;
						UF_MODL_ask_edge_faces(EdgeTag, &face_list);

						//获得链表数量
						int face_count;
						UF_MODL_ask_list_count(face_list, &face_count);

						for (int k = 0; k < face_count; k++)
						{
							//获取链表?的tag
							tag_t FaceTag = NULL_TAG;
							UF_MODL_ask_list_item(face_list, k, &FaceTag);

							if (EachFace->Tag() != FaceTag)
							{
								NXObjectManager ObjectManager;
								TaggedObject* pTaggedObject = ObjectManager.Get(FaceTag);
								Face* pFace = dynamic_cast<Face*>(pTaggedObject);

								if (pFace->SolidFaceType() == Face::FaceTypeBlending
									&& Is_Face_in_lpFace(EachFace, SealFace_HookFaceRib) == -1)
								{
									//UF_OBJ_set_color(EachFace->Tag(),216);
									CylinderConicalRevolution_FaceVector.push_back(EachFace);
									RemoveDplicateFace(CylinderConicalRevolution_FaceVector);
								}
							}
						}
					}

				}
			}
		}
		else if (EachFace->SolidFaceType() == Face::FaceTypeSurfaceOfRevolution)
		{
			////或者是回转面的时候,
			double FaceRad; //曲率半径
			bool Flag = true;
			std::vector<Edge*>EachFace_EdgeVector;
			EachFace_EdgeVector = EachFace->GetEdges();
			get_face_maxRad(EachFace, FaceRad);
			for (std::vector<Edge*>::size_type j = 0; j != EachFace_EdgeVector.size(); j++)
			{
				double Length = EachFace_EdgeVector[j]->GetLength();
				if (Length>300)
				{
					Flag = false;
					break;
				}
			}
			if (Flag&&FaceRad>80)
			{
				std::vector<Face*> OutAdjacentFaces;
				get_External_Adjacent_Faces(EachFace, OutAdjacentFaces);
				for (int l = 0; l < OutAdjacentFaces.size(); l++)
				{
					Face* EachAdjFace = OutAdjacentFaces[l];
					if (EachAdjFace->SolidFaceType() == Face::FaceTypePlanar || EachAdjFace->SolidFaceType() == Face::FaceTypeParametric)
					{
						//UF_OBJ_set_color(EachFace->Tag(),186);

						SealFace_HookFaceRib.push_back(EachFace);
						RemoveDplicateFace(SealFace_HookFaceRib);
					}
					else if (EachAdjFace->SolidFaceType() == Face::FaceTypeBlending &&
						Is_Face_in_lpFace(EachFace, SealFace_HookFaceRib) == -1)
					{
						//UF_OBJ_set_color(EachFace->Tag(),216);
						CylinderConicalRevolution_FaceVector.push_back(EachFace);
						RemoveDplicateFace(CylinderConicalRevolution_FaceVector);
					}
				}
			}
		}
	}

	/*num0=SeedFace.size()-1;
	MT_set_progress_range(&aa, 0, num0);
	NowNum=0;*/
	//筋
	for (std::vector<Face*>::size_type i = 0; i != SeedFace.size(); i++)
	{
		/*MT_set_progress_pos(&aa, NowNum++);*/
		UF_UI_set_status("筋特征识别");
		Face* EachFace = SeedFace[i];

		std::vector<Face*> OutAdjacentFaces, InnerAdjacentFaces;
		get_External_Adjacent_Faces(EachFace, OutAdjacentFaces);
		get_Inner_Adjacent_Faces(EachFace, InnerAdjacentFaces);
		bool IsTopFace = true;
		for (int l = 0; l < OutAdjacentFaces.size(); l++)
		{
			Face* EachAdjFace = OutAdjacentFaces[l];
			if (EachAdjFace->Tag() == TopPlaneFace->Tag() || EachAdjFace->Tag() == BottomPlaneFace->Tag() ||
				Is_Face_in_lpFace(EachAdjFace, ParallelPlaneFace) != -1)
			{
				IsTopFace = false;
				break;
			}
			else if (EachAdjFace->SolidFaceType() == Face::FaceTypeConical &&
				Is_Face_in_lpFace(EachAdjFace, SeedFace) != -1)
			{
				std::vector<Face*> OutAdjancentFaces1;
				get_External_Adjacent_Faces(EachAdjFace, OutAdjancentFaces1);
				for (std::vector<Face*>::size_type l = 0; l != OutAdjancentFaces1.size(); l++)
				{
					Face* EachAdjacentFace1 = OutAdjancentFaces1[l];
					if (EachAdjacentFace1->SolidFaceType() == Face::FaceType::FaceTypePlanar)
					{
						if (EachAdjacentFace1->Tag() == TopPlaneFace->Tag() || EachAdjacentFace1->Tag() == BottomPlaneFace->Tag() ||
							Is_Face_in_lpFace(EachAdjacentFace1, ParallelPlaneFace) != -1)
						{
							IsTopFace = false;
							break;
						}
					}
				}

			}
			else if (EachAdjFace->SolidFaceType() == Face::FaceTypePlanar)
			{
				int num = Get_FullCircle_Num1(EachAdjFace);
				if (num>0)
				{
					IsTopFace = false;
					break;
				}
			}
		}
		for (int l = 0; l < InnerAdjacentFaces.size(); l++)
		{
			Face* EachAdjFace = InnerAdjacentFaces[l];
			if (EachAdjFace->SolidFaceType() == Face::FaceTypePlanar)
			{
				IsTopFace = false;
				break;
			}
		}

		if (IsTopFace)
		{
			//UF_OBJ_set_color(EachFace->Tag(),186);
			SealFace_HookFaceRib.push_back(EachFace);
			RemoveDplicateFace(SealFace_HookFaceRib);
		}
	}
	//槽
	/*num0=CylinderConicalRevolution_FaceVector.size()-1;
	MT_set_progress_range(&aa, 0, num0);
	NowNum=0;*/
	for (std::vector<Face*>::size_type i = 0; i != CylinderConicalRevolution_FaceVector.size(); i++)
	{
		/*MT_set_progress_pos(&aa, NowNum++);*/
		UF_UI_set_status("下陷槽特征识别");
		Face* EachFace = CylinderConicalRevolution_FaceVector[i];
		std::vector<Face*> AdjacentFaces;
		get_External_Adjacent_Faces(EachFace, AdjacentFaces);


		bool IsTopFace = true;

		for (int l = 0; l < AdjacentFaces.size(); l++)
		{
			Face* EachAdjFace = AdjacentFaces[l];
			if (EachAdjFace->SolidFaceType() == Face::FaceTypePlanar)
			{
				IsTopFace = false;
				break;
			}

		}

		if (IsTopFace && Is_Face_in_lpFace(EachFace, SealFace_HookFaceRib) == -1)
		{
			//UF_OBJ_set_color(EachFace->Tag(),216);
			SealFace_SubsidenceGroove.push_back(EachFace);

		}
	}


	//MT_delete_progress_bar(&aa);//删除进度条
	//UF_unload_library(library_name);
}
void CreateSubsidenceGrooveFeature(std::vector<NXOpen::Face*>SealFace_SubsidenceGroove, std::vector<SubsidenceGroove*>&Feature_SubsidenceGroove, Face *_ApproachFace)
{
	//===============================DEFINE PROGRESS Begin===================================================================

	//char *library_name = "D:\\ug10\\UGII\\libdisp.dll";
	//typedef void(*create_progress_bar)(int v1, bool v2, long *v3);//定义传参
	//create_progress_bar MT_create_progress_bar = NULL;
	//UF_load_library(library_name, "?MT_create_progress_bar@@YA_NH_NPEAJ@Z", (UF_load_f_p_t *)&MT_create_progress_bar);
	//typedef void(*set_progress_pos)(long *v1, int v2);//定义传参
	//set_progress_pos MT_set_progress_pos = NULL;
	//UF_load_library(library_name, "?MT_set_progress_pos@@YAXPEAJH@Z", (UF_load_f_p_t *)&MT_set_progress_pos);
	//typedef void(*show_progress_bar)(long *v1);//定义传参
	//show_progress_bar MT_show_progress_bar = NULL;
	//UF_load_library(library_name, "?MT_show_progress_bar@@YAXPEAJ@Z", (UF_load_f_p_t *)&MT_show_progress_bar);
	//typedef void(*set_progress_range)(long *v1, int v2, int v3);//定义传参
	//set_progress_range MT_set_progress_range = NULL;
	//UF_load_library(library_name, "?MT_set_progress_range@@YAXPEAJHH@Z", (UF_load_f_p_t *)&MT_set_progress_range);
	//typedef __int64(*ask_progress_cue_context)(void);//定义传参
	//ask_progress_cue_context MT_ask_progress_cue_context = NULL;
	//UF_load_library(library_name, "?MT_ask_progress_cue_context@@YAHXZ", (UF_load_f_p_t *)&MT_ask_progress_cue_context);
	//typedef __int64(*delete_progress_bar)(long *v1);//定义传参
	//delete_progress_bar MT_delete_progress_bar = NULL;
	//UF_load_library(library_name, "?MT_delete_progress_bar@@YAXPEAJ@Z", (UF_load_f_p_t *)&MT_delete_progress_bar);
	//typedef __int64(*set_progress_text)(long *v1, char *v2, bool v3);//定义传参
	//set_progress_text MT_set_progress_text = NULL;
	//UF_load_library(library_name, "?MT_set_progress_text@@YAXPEAJPEAD_N@Z", (UF_load_f_p_t *)&MT_set_progress_text);
	//if (MT_ask_progress_cue_context == NULL || MT_create_progress_bar == NULL || MT_show_progress_bar == NULL
	//	|| MT_set_progress_text == NULL || MT_set_progress_range == NULL || MT_set_progress_pos == NULL
	//	|| MT_delete_progress_bar == NULL)
	//{
	//	uc1601("进度条报错提示", 1);
	//	return;
	//}

	//__int64 cc = MT_ask_progress_cue_context();
	//long aa = 0;
	//MT_create_progress_bar(cc, true, &aa);//true和false控制是否显示百分比数字
	//MT_show_progress_bar(&aa);
	//MT_set_progress_text(&aa, "Loading", true);//此处用中文好像不显示

	//===============================DEFINE PROGRESS END===================================================================
	std::vector<Face*>AllSealFaces;
	for (std::vector<Face*>::size_type i = 0; i != SealFace_SubsidenceGroove.size(); i++)
	{
		Face *EachFace;
		EachFace = SealFace_SubsidenceGroove[i];
		AllSealFaces.push_back(EachFace);
		SubsidenceGroove*Feature = new SubsidenceGroove;
		Feature->TopFaceVector.push_back(EachFace);
		Feature_SubsidenceGroove.push_back(Feature);
	}

	/*while(AllSealFaces.size()!=0)
	{
	SubsidenceGroove *Feature=new SubsidenceGroove;
	std::vector<NXOpen::Face*>FirstFaces;
	FirstFaces.clear();
	CombineSealFace(FirstFaces,AllSealFaces);
	PutFaceVectorIntoFaceVector(FirstFaces,Feature->TopFaceVector);
	OrderCircularGroove(Feature->TopFaceVector,_ApproachFace);
	Feature_SubsidenceGroove.push_back(Feature);
	}*/

	int num0 = SealFace_SubsidenceGroove.size() - 1;
	/*MT_set_progress_range(&aa, 0, num0);*/
	int NowNum = 0;


	for (std::vector<SubsidenceGroove*>::size_type i = 0; i != Feature_SubsidenceGroove.size(); i++)
	{
		SubsidenceGroove* EachSubsidenceGroove = Feature_SubsidenceGroove[i];
		for (std::vector<Face*>::size_type j = 0; j != EachSubsidenceGroove->TopFaceVector.size(); j++)
		{
			/*MT_set_progress_pos(&aa, NowNum++);*/
			UF_UI_set_status("下陷槽特征");
			Face *EachFace;
			EachFace = Feature_SubsidenceGroove[i]->TopFaceVector[j];
			std::vector<Face*>EachAd_FaceVector;
			get_External_Adjacent_Faces(EachFace, EachAd_FaceVector);

			for (std::vector<Face*>::size_type t = 0; t != EachAd_FaceVector.size(); t++)
			{
				Face *OtherFace;
				OtherFace = EachAd_FaceVector[t];
				if (Is_Face_in_lpFace(OtherFace, Feature_SubsidenceGroove[i]->TopFaceVector) == -1)
				{
					//Feature_SubsidenceGroove[i]->BottomCornerFaceVector.push_back(OtherFace);
					if (OtherFace->SolidFaceType() == Face::FaceTypeBlending)
					{
						Feature_SubsidenceGroove[i]->BottomCornerFaceVector.push_back(OtherFace);
					}
					else if (OtherFace->SolidFaceType() == Face::FaceTypeConical ||
						OtherFace->SolidFaceType() == Face::FaceTypeCylindrical || OtherFace->SolidFaceType() == Face::FaceTypeSurfaceOfRevolution)
					{
						double Rad;
						get_face_maxRad(OtherFace, Rad);
						if (Rad>50)
						{
							continue;
						}
						else
						{
							Feature_SubsidenceGroove[i]->BottomCornerFaceVector.push_back(OtherFace);
						}

					}
				}
			}
		}
		//OrderSingleFeature(Feature_SubsidenceGroove[i]->BottomCornerFaceVector);
	}

	//MT_delete_progress_bar(&aa);//删除进度条
	//UF_unload_library(library_name);
}
void PlanerBlindGrooveRecognition(std::vector<NXOpen::Face*>AllFaces, Face* BottomPlaneFace, Face* TopPlaneFace,
	std::vector<Face*> ParallelPlaneFace, std::vector<NXOpen::Face*>&SealFace_PlanerBlindGroove)
{
	//===============================DEFINE PROGRESS Begin===================================================================
	//char *library_name = "D:\\ug10\\UGII\\libdisp.dll";
	//typedef void(*create_progress_bar)(int v1, bool v2, long *v3);//定义传参
	//create_progress_bar MT_create_progress_bar = NULL;
	//UF_load_library(library_name, "?MT_create_progress_bar@@YA_NH_NPEAJ@Z", (UF_load_f_p_t *)&MT_create_progress_bar);
	//typedef void(*set_progress_pos)(long *v1, int v2);//定义传参
	//set_progress_pos MT_set_progress_pos = NULL;
	//UF_load_library(library_name, "?MT_set_progress_pos@@YAXPEAJH@Z", (UF_load_f_p_t *)&MT_set_progress_pos);
	//typedef void(*show_progress_bar)(long *v1);//定义传参
	//show_progress_bar MT_show_progress_bar = NULL;
	//UF_load_library(library_name, "?MT_show_progress_bar@@YAXPEAJ@Z", (UF_load_f_p_t *)&MT_show_progress_bar);
	//typedef void(*set_progress_range)(long *v1, int v2, int v3);//定义传参
	//set_progress_range MT_set_progress_range = NULL;
	//UF_load_library(library_name, "?MT_set_progress_range@@YAXPEAJHH@Z", (UF_load_f_p_t *)&MT_set_progress_range);
	//typedef __int64(*ask_progress_cue_context)(void);//定义传参
	//ask_progress_cue_context MT_ask_progress_cue_context = NULL;
	//UF_load_library(library_name, "?MT_ask_progress_cue_context@@YAHXZ", (UF_load_f_p_t *)&MT_ask_progress_cue_context);
	//typedef __int64(*delete_progress_bar)(long *v1);//定义传参
	//delete_progress_bar MT_delete_progress_bar = NULL;
	//UF_load_library(library_name, "?MT_delete_progress_bar@@YAXPEAJ@Z", (UF_load_f_p_t *)&MT_delete_progress_bar);
	//typedef __int64(*set_progress_text)(long *v1, char *v2, bool v3);//定义传参
	//set_progress_text MT_set_progress_text = NULL;
	//UF_load_library(library_name, "?MT_set_progress_text@@YAXPEAJPEAD_N@Z", (UF_load_f_p_t *)&MT_set_progress_text);
	//if (MT_ask_progress_cue_context == NULL || MT_create_progress_bar == NULL || MT_show_progress_bar == NULL
	//	|| MT_set_progress_text == NULL || MT_set_progress_range == NULL || MT_set_progress_pos == NULL
	//	|| MT_delete_progress_bar == NULL)
	//{
	//	uc1601("进度条报错提示", 1);
	//	return;
	//}

	//__int64 cc = MT_ask_progress_cue_context();
	//long aa = 0;
	//MT_create_progress_bar(cc, true, &aa);//true和false控制是否显示百分比数字
	//MT_show_progress_bar(&aa);
	//MT_set_progress_text(&aa, "Loading", true);//此处用中文好像不显示

	//===============================DEFINE PROGRESS END===================================================================
	std::vector<Face*> AllPlaneFaces;
	for (std::vector<Face*>::size_type i = 0; i != AllFaces.size(); i++)
	{
		Face* EachFace = AllFaces[i];

		if (EachFace->SolidFaceType() == Face::FaceType::FaceTypePlanar)
		{
			if (EachFace->Tag() != TopPlaneFace->Tag() && EachFace->Tag() != BottomPlaneFace->Tag()
				&& Is_Face_in_lpFace(EachFace, ParallelPlaneFace) == -1)
			{
				/*Vector3d Normal_Vector,MainNormal;
				get_MainNormal_fr_plane(BeginFace, Normal_Vector);
				get_MainNormal_fr_plane(EachFace, MainNormal);
				double angle = get_Angle_Two_vector3d(MainNormal, Normal_Vector);
				angle = angle / PI * 180;*/
				AllPlaneFaces.push_back(EachFace);
			}
		}
	}
	//////////////////////////////////////////////////////
	std::vector<Face*> CornerFaces;
	CornerFaces.clear();
	for (std::vector<Face*>::size_type i = 0; i != AllPlaneFaces.size(); i++)
	{
		Face* EachPlaneFace = AllPlaneFaces[i];

		uf_list_p_t edge_list;
		UF_MODL_ask_face_edges(EachPlaneFace->Tag(), &edge_list);

		//获取链表的数量
		int count;
		UF_MODL_ask_list_count(edge_list, &count);

		for (int j = 0; j < count; j++)
		{
			//获取链表里的tag
			tag_t EdgeTag = NULL_TAG;
			UF_MODL_ask_list_item(edge_list, j, &EdgeTag);
			//获取边的光顺性
			logical is_smooth;
			UF_MODL_ask_edge_smoothness(EdgeTag, 0, &is_smooth);

			if (is_smooth == true)
			{
				//边找?
				uf_list_p_t face_list;
				UF_MODL_ask_edge_faces(EdgeTag, &face_list);

				//获得链表数量
				int face_count;
				UF_MODL_ask_list_count(face_list, &face_count);

				for (int k = 0; k < face_count; k++)
				{
					//获取链表?的tag
					tag_t FaceTag = NULL_TAG;
					UF_MODL_ask_list_item(face_list, k, &FaceTag);

					if (EachPlaneFace->Tag() != FaceTag)
					{
						NXObjectManager ObjectManager;
						TaggedObject* pTaggedObject = ObjectManager.Get(FaceTag);
						Face* pFace = dynamic_cast<Face*>(pTaggedObject);
						if (pFace->SolidFaceType() == Face::FaceTypeBlending ||
							pFace->SolidFaceType() == Face::FaceTypeCylindrical ||
							pFace->SolidFaceType() == Face::FaceTypeSurfaceOfRevolution)
						{
							double CornerRad;
							get_face_maxRad(pFace, CornerRad);
							if (CornerRad < 10)
							{
								CornerFaces.push_back(pFace);
							}

						}
					}
				}
			}
		}
	}


	for (std::vector<Face*>::size_type i = 0; i != AllPlaneFaces.size(); i++)
	{
		Face* EachPlaneFace = AllPlaneFaces[i];
		std::vector<Face*> AdjacentFaces;
		get_External_Adjacent_Faces(EachPlaneFace, AdjacentFaces);
		bool Flag = 1; int CornerNum = 0;
		for (std::vector<Face*>::size_type j = 0; j != AdjacentFaces.size(); j++)
		{
			Face* EachAdjFace = AdjacentFaces[j];
			if (Is_Face_in_lpFace(EachAdjFace, CornerFaces) != -1)
			{
				CornerNum++;
			}
			else
			{
				Flag = 0;
				break;
			}
		}
		if (Flag&&CornerNum>1)
		{
			SealFace_PlanerBlindGroove.push_back(EachPlaneFace);
		}
	}

	//int num0=PlanerFaces.size()-1;
	//MT_set_progress_range(&aa, 0, num0);
	//int NowNum=0;
	//for(std::vector<Face*>::size_type i=0;i!=PlanerFaces.size();i++)
	//{
	//	MT_set_progress_pos(&aa, NowNum++);
	//	Face *EachFace;
	//	EachFace=PlanerFaces[i];
	//	std::vector<Face*>EachAd_FaceVector;
	//	get_External_Adjacent_Faces(EachFace,EachAd_FaceVector);
	//	bool Flag=1;int CornerNum=0;
	//	for(std::vector<Face*>::size_type j=0;j!=EachAd_FaceVector.size();j++)
	//	{
	//		Face *EachCornerFace;
	//		EachCornerFace=EachAd_FaceVector[j];

	//		double Angle;std::vector<Edge*>CorEdge;
	//		GetEdge_From_TwoFaces(EachFace,EachCornerFace,CorEdge);
	//		get_FaceAngle(EachFace,EachCornerFace,CorEdge[0],Angle);
	//		Angle=Angle/PI*180;

	//		if(Angle<181&&Angle>0)
	//		{
	//			double CornerRad;
	//			get_face_maxRad(EachCornerFace,CornerRad);
	//			if(CornerRad<5)
	//			{
	//				CornerNum++;
	//			}
	//			else
	//			{
	//				Flag=0;
	//				break;
	//			}
	//		}
	//		else
	//		{
	//			Flag=0;
	//			break;
	//		}

	//	}
	//	if(Flag&&CornerNum>1)
	//	{
	//		//UF_OBJ_set_color(EachFace->Tag(),186);
	//		SealFace_PlanerBlindGroove.push_back(EachFace);
	//	}
	//}

	//MT_delete_progress_bar(&aa);//删除进度条
	//UF_unload_library(library_name);
}
//构建平面浅槽特征
void CreatePlanerBlindGrooveFeature(std::vector<NXOpen::Face*>SealFace_PlanerBlindGroove, std::vector<PlanerBlindGroove*>&Feature_PlanerBlindGroove)
{
	//===============================DEFINE PROGRESS Begin===================================================================
	//char *library_name = "D:\\ug10\\UGII\\libdisp.dll";
	//typedef void(*create_progress_bar)(int v1, bool v2, long *v3);//定义传参
	//create_progress_bar MT_create_progress_bar = NULL;
	//UF_load_library(library_name, "?MT_create_progress_bar@@YA_NH_NPEAJ@Z", (UF_load_f_p_t *)&MT_create_progress_bar);
	//typedef void(*set_progress_pos)(long *v1, int v2);//定义传参
	//set_progress_pos MT_set_progress_pos = NULL;
	//UF_load_library(library_name, "?MT_set_progress_pos@@YAXPEAJH@Z", (UF_load_f_p_t *)&MT_set_progress_pos);
	//typedef void(*show_progress_bar)(long *v1);//定义传参
	//show_progress_bar MT_show_progress_bar = NULL;
	//UF_load_library(library_name, "?MT_show_progress_bar@@YAXPEAJ@Z", (UF_load_f_p_t *)&MT_show_progress_bar);
	//typedef void(*set_progress_range)(long *v1, int v2, int v3);//定义传参
	//set_progress_range MT_set_progress_range = NULL;
	//UF_load_library(library_name, "?MT_set_progress_range@@YAXPEAJHH@Z", (UF_load_f_p_t *)&MT_set_progress_range);
	//typedef __int64(*ask_progress_cue_context)(void);//定义传参
	//ask_progress_cue_context MT_ask_progress_cue_context = NULL;
	//UF_load_library(library_name, "?MT_ask_progress_cue_context@@YAHXZ", (UF_load_f_p_t *)&MT_ask_progress_cue_context);
	//typedef __int64(*delete_progress_bar)(long *v1);//定义传参
	//delete_progress_bar MT_delete_progress_bar = NULL;
	//UF_load_library(library_name, "?MT_delete_progress_bar@@YAXPEAJ@Z", (UF_load_f_p_t *)&MT_delete_progress_bar);
	//typedef __int64(*set_progress_text)(long *v1, char *v2, bool v3);//定义传参
	//set_progress_text MT_set_progress_text = NULL;
	//UF_load_library(library_name, "?MT_set_progress_text@@YAXPEAJPEAD_N@Z", (UF_load_f_p_t *)&MT_set_progress_text);
	//if (MT_ask_progress_cue_context == NULL || MT_create_progress_bar == NULL || MT_show_progress_bar == NULL
	//	|| MT_set_progress_text == NULL || MT_set_progress_range == NULL || MT_set_progress_pos == NULL
	//	|| MT_delete_progress_bar == NULL)
	//{
	//	uc1601("进度条报错提示", 1);
	//	return;
	//}

	//__int64 cc = MT_ask_progress_cue_context();
	//long aa = 0;
	//MT_create_progress_bar(cc, true, &aa);//true和false控制是否显示百分比数字
	//MT_show_progress_bar(&aa);
	//MT_set_progress_text(&aa, "CreatePlanerBlindGrooveFeature", true);//此处用中文好像不显示

	//int num0=SealFace_PlanerBlindGroove.size()-1;
	//MT_set_progress_range(&aa, 0, num0);
	//int NowNum=0;
	//===============================DEFINE PROGRESS END===================================================================

	for (std::vector<Face*>::size_type i = 0; i != SealFace_PlanerBlindGroove.size(); i++)
	{
		/*MT_set_progress_pos(&aa, NowNum++);*/
		UF_UI_set_status("平底槽特征");
		Face *EachFace;
		EachFace = SealFace_PlanerBlindGroove[i];
		PlanerBlindGroove *Feature = new PlanerBlindGroove;
		Feature->BottomFaceVector.push_back(EachFace);

		uf_list_p_t edge_list;
		UF_MODL_ask_face_edges(EachFace->Tag(), &edge_list);

		//获取链表的数量
		int count;
		UF_MODL_ask_list_count(edge_list, &count);

		for (int j = 0; j < count; j++)
		{
			//获取链表里的tag
			tag_t EdgeTag = NULL_TAG;
			UF_MODL_ask_list_item(edge_list, j, &EdgeTag);
			//获取边的光顺性
			logical is_smooth;
			UF_MODL_ask_edge_smoothness(EdgeTag, 0, &is_smooth);

			if (is_smooth == true)
			{
				//边找?
				uf_list_p_t face_list;
				UF_MODL_ask_edge_faces(EdgeTag, &face_list);

				//获得链表数量
				int face_count;
				UF_MODL_ask_list_count(face_list, &face_count);

				for (int k = 0; k < face_count; k++)
				{
					//获取链表?的tag
					tag_t FaceTag = NULL_TAG;
					UF_MODL_ask_list_item(face_list, k, &FaceTag);

					if (EachFace->Tag() != FaceTag)
					{
						NXObjectManager ObjectManager;
						TaggedObject* pTaggedObject = ObjectManager.Get(FaceTag);
						Face* pFace = dynamic_cast<Face*>(pTaggedObject);
						if (pFace->SolidFaceType() == Face::FaceTypeBlending ||
							pFace->SolidFaceType() == Face::FaceTypeCylindrical ||
							pFace->SolidFaceType() == Face::FaceTypeSurfaceOfRevolution)
						{
							double CornerRad;
							get_face_maxRad(pFace, CornerRad);
							if (CornerRad < 10)
							{
								Feature->BottomCornerFaceVector.push_back(pFace);
							}
						}
					}
				}
			}
		}



		//std::vector<Face*>EachAd_FaceVector;
		//get_External_Adjacent_Faces(EachFace,EachAd_FaceVector);

		//bool Flag=1;
		////找底角面
		//for(std::vector<Face*>::size_type j=0;j!=EachAd_FaceVector.size();j++)
		//{
		//	Face *EachCornerFace;
		//	EachCornerFace=EachAd_FaceVector[j];

		//	double Angle;std::vector<Edge*>CorEdge;
		//	GetEdge_From_TwoFaces(EachFace,EachCornerFace,CorEdge);
		//	get_FaceAngle(EachFace,EachCornerFace,CorEdge[0],Angle);
		//	Angle=Angle/PI*180;

		//	if(Angle<181&&Angle>0)
		//	{
		//		double CornerRad;
		//		get_face_maxRad(EachCornerFace,CornerRad);
		//		if(CornerRad<5)
		//		{
		//			Feature->BottomCornerFaceVector.push_back(EachCornerFace);
		//		}
		//		else
		//		{
		//			Flag=0;
		//			break;
		//		}
		//	}
		//	else
		//	{
		//		Flag=0;
		//		break;
		//	}

		//}

		//找侧面
		for (std::vector<Face*>::size_type t = 0; t != Feature->BottomCornerFaceVector.size(); t++)
		{
			Face *EachCornerFace;
			EachCornerFace = Feature->BottomCornerFaceVector[t];
			std::vector<Face*>ConnerAd_FaceVector;
			get_Adjacent_Faces(EachCornerFace, ConnerAd_FaceVector);
			for (std::vector<Face*>::size_type z = 0; z != ConnerAd_FaceVector.size(); z++)
			{
				Face *EachSideFace;
				EachSideFace = ConnerAd_FaceVector[z];
				if (EachSideFace != EachFace&&Is_Face_in_lpFace(EachSideFace, Feature->BottomCornerFaceVector) == -1
					&& Is_Face_in_lpFace(EachFace, Feature->SideFaceVector) == -1)
				{
					Feature->SideFaceVector.push_back(EachSideFace);
				}
			}

		}


		/*if(Flag&&Feature->SideFaceVector.size()>0&&Feature->BottomCornerFaceVector.size()>0)
		{*/
		//OrderSingleFeature(Feature->SideFaceVector);
		Feature_PlanerBlindGroove.push_back(Feature);
		//}

	}
	//MT_delete_progress_bar(&aa);//删除进度条
	//UF_unload_library(library_name);
}

void PassGrooveRecognition(std::vector<NXOpen::Face*>AllFaces, std::vector<NXOpen::Face*>&SealFace_PassGroove)
{
	//===============================DEFINE PROGRESS Begin===================================================================
	//char *library_name = "D:\\ug10\\UGII\\libdisp.dll";
	//typedef void(*create_progress_bar)(int v1, bool v2, long *v3);//定义传参
	//create_progress_bar MT_create_progress_bar = NULL;
	//UF_load_library(library_name, "?MT_create_progress_bar@@YA_NH_NPEAJ@Z", (UF_load_f_p_t *)&MT_create_progress_bar);
	//typedef void(*set_progress_pos)(long *v1, int v2);//定义传参
	//set_progress_pos MT_set_progress_pos = NULL;
	//UF_load_library(library_name, "?MT_set_progress_pos@@YAXPEAJH@Z", (UF_load_f_p_t *)&MT_set_progress_pos);
	//typedef void(*show_progress_bar)(long *v1);//定义传参
	//show_progress_bar MT_show_progress_bar = NULL;
	//UF_load_library(library_name, "?MT_show_progress_bar@@YAXPEAJ@Z", (UF_load_f_p_t *)&MT_show_progress_bar);
	//typedef void(*set_progress_range)(long *v1, int v2, int v3);//定义传参
	//set_progress_range MT_set_progress_range = NULL;
	//UF_load_library(library_name, "?MT_set_progress_range@@YAXPEAJHH@Z", (UF_load_f_p_t *)&MT_set_progress_range);
	//typedef __int64(*ask_progress_cue_context)(void);//定义传参
	//ask_progress_cue_context MT_ask_progress_cue_context = NULL;
	//UF_load_library(library_name, "?MT_ask_progress_cue_context@@YAHXZ", (UF_load_f_p_t *)&MT_ask_progress_cue_context);
	//typedef __int64(*delete_progress_bar)(long *v1);//定义传参
	//delete_progress_bar MT_delete_progress_bar = NULL;
	//UF_load_library(library_name, "?MT_delete_progress_bar@@YAXPEAJ@Z", (UF_load_f_p_t *)&MT_delete_progress_bar);
	//typedef __int64(*set_progress_text)(long *v1, char *v2, bool v3);//定义传参
	//set_progress_text MT_set_progress_text = NULL;
	//UF_load_library(library_name, "?MT_set_progress_text@@YAXPEAJPEAD_N@Z", (UF_load_f_p_t *)&MT_set_progress_text);
	//if (MT_ask_progress_cue_context == NULL || MT_create_progress_bar == NULL || MT_show_progress_bar == NULL
	//	|| MT_set_progress_text == NULL || MT_set_progress_range == NULL || MT_set_progress_pos == NULL
	//	|| MT_delete_progress_bar == NULL)
	//{
	//	uc1601("进度条报错提示", 1);
	//	return;
	//}

	//__int64 cc = MT_ask_progress_cue_context();
	//long aa = 0;
	//MT_create_progress_bar(cc, true, &aa);//true和false控制是否显示百分比数字
	//MT_show_progress_bar(&aa);
	//MT_set_progress_text(&aa, "Loading", true);//此处用中文好像不显示

	//===============================DEFINE PROGRESS END===================================================================
	std::vector<NXOpen::Face*>PlanerFaces;
	for (std::vector<Face*>::size_type i = 0; i != AllFaces.size(); i++)
	{
		Face *EachFace;
		EachFace = AllFaces[i];
		if (EachFace->SolidFaceType() == Face::FaceTypePlanar)
		{
			PlanerFaces.push_back(EachFace);
		}
	}
	//////////////////////////////////////////////////////

	/*int num0=PlanerFaces.size()-1;
	MT_set_progress_range(&aa, 0, num0);
	int NowNum=0;*/
	for (std::vector<Face*>::size_type i = 0; i != PlanerFaces.size(); i++)
	{
		/*MT_set_progress_pos(&aa, NowNum++);*/
		UF_UI_set_status("通槽特征识别");
		Face *EachFace;
		EachFace = PlanerFaces[i];
		std::vector<Edge*>EachInner_EdgeVector;
		get_Inner_Edge(EachFace, EachInner_EdgeVector);
		std::vector<Edge*>NoComplete_EdgeVector;
		//找正确的内边
		int CompleteEdgeNum = 0;
		for (std::vector<Edge*>::size_type j = 0; j != EachInner_EdgeVector.size(); j++)
		{
			Edge *EachEdge;
			EachEdge = EachInner_EdgeVector[j];
			if (IsCircleEdgeComplete(EachEdge) == 0)
			{
				NoComplete_EdgeVector.push_back(EachEdge);
			}
			else
			{
				CompleteEdgeNum++;
			}
		}
		if (CompleteEdgeNum == 0){ continue; }//面上必须有内侧完整圆
		//找顶面的下一个邻面
		std::vector<Face*>Next_FaceVector;
		for (std::vector<Edge*>::size_type j = 0; j != NoComplete_EdgeVector.size(); j++)
		{
			Edge *EachEdge;
			EachEdge = NoComplete_EdgeVector[j];
			std::vector<Face*>Temp_FaceVector;
			Temp_FaceVector = EachEdge->GetFaces();
			for (std::vector<Face*>::size_type t = 0; t != Temp_FaceVector.size(); t++)
			{
				Face *TempFace;
				TempFace = Temp_FaceVector[t];
				if (TempFace != EachFace&&Is_Face_in_lpFace(TempFace, Next_FaceVector) == -1)
				{
					Next_FaceVector.push_back(TempFace);
					//UF_OBJ_set_color(TempFace->Tag(),186);
				}
			}
		}

		if (Next_FaceVector.size() != 0)
		{
			//UF_OBJ_set_color(EachFace->Tag(),186);
			SealFace_PassGroove.push_back(EachFace);
		}

	}

	//MT_delete_progress_bar(&aa);//删除进度条
	//UF_unload_library(library_name);
}

//构建通槽特征
void CreatePassGrooveFeature(std::vector<NXOpen::Face*>SealFace_PassGroove, std::vector<PassGroove*>&Feature_PassGroove)
{
	//===============================DEFINE PROGRESS Begin===================================================================
	//char *library_name = "D:\\ug10\\UGII\\libdisp.dll";
	//typedef void(*create_progress_bar)(int v1, bool v2, long *v3);//定义传参
	//create_progress_bar MT_create_progress_bar = NULL;
	//UF_load_library(library_name, "?MT_create_progress_bar@@YA_NH_NPEAJ@Z", (UF_load_f_p_t *)&MT_create_progress_bar);
	//typedef void(*set_progress_pos)(long *v1, int v2);//定义传参
	//set_progress_pos MT_set_progress_pos = NULL;
	//UF_load_library(library_name, "?MT_set_progress_pos@@YAXPEAJH@Z", (UF_load_f_p_t *)&MT_set_progress_pos);
	//typedef void(*show_progress_bar)(long *v1);//定义传参
	//show_progress_bar MT_show_progress_bar = NULL;
	//UF_load_library(library_name, "?MT_show_progress_bar@@YAXPEAJ@Z", (UF_load_f_p_t *)&MT_show_progress_bar);
	//typedef void(*set_progress_range)(long *v1, int v2, int v3);//定义传参
	//set_progress_range MT_set_progress_range = NULL;
	//UF_load_library(library_name, "?MT_set_progress_range@@YAXPEAJHH@Z", (UF_load_f_p_t *)&MT_set_progress_range);
	//typedef __int64(*ask_progress_cue_context)(void);//定义传参
	//ask_progress_cue_context MT_ask_progress_cue_context = NULL;
	//UF_load_library(library_name, "?MT_ask_progress_cue_context@@YAHXZ", (UF_load_f_p_t *)&MT_ask_progress_cue_context);
	//typedef __int64(*delete_progress_bar)(long *v1);//定义传参
	//delete_progress_bar MT_delete_progress_bar = NULL;
	//UF_load_library(library_name, "?MT_delete_progress_bar@@YAXPEAJ@Z", (UF_load_f_p_t *)&MT_delete_progress_bar);
	//typedef __int64(*set_progress_text)(long *v1, char *v2, bool v3);//定义传参
	//set_progress_text MT_set_progress_text = NULL;
	//UF_load_library(library_name, "?MT_set_progress_text@@YAXPEAJPEAD_N@Z", (UF_load_f_p_t *)&MT_set_progress_text);
	//if (MT_ask_progress_cue_context == NULL || MT_create_progress_bar == NULL || MT_show_progress_bar == NULL
	//	|| MT_set_progress_text == NULL || MT_set_progress_range == NULL || MT_set_progress_pos == NULL
	//	|| MT_delete_progress_bar == NULL)
	//{
	//	uc1601("进度条报错提示", 1);
	//	return;
	//}

	//__int64 cc = MT_ask_progress_cue_context();
	//long aa = 0;
	//MT_create_progress_bar(cc, true, &aa);//true和false控制是否显示百分比数字
	//MT_show_progress_bar(&aa);
	//MT_set_progress_text(&aa, "Loading", true);//此处用中文好像不显示

	//int num0=SealFace_PassGroove.size()-1;
	//MT_set_progress_range(&aa, 0, num0);
	//int NowNum=0;
	//===============================DEFINE PROGRESS END===================================================================
	for (std::vector<Face*>::size_type i = 0; i != SealFace_PassGroove.size(); i++)
	{
		/*MT_set_progress_pos(&aa, NowNum++);*/
		UF_UI_set_status("通槽特征");

		Face *EachFace;
		EachFace = SealFace_PassGroove[i];
		PassGroove*Feature = new PassGroove;
		Feature->TopFaceVector.push_back(EachFace);

		std::vector<Edge*>EachInner_EdgeVector;
		get_Inner_Edge(EachFace, EachInner_EdgeVector);
		std::vector<Edge*>NoComplete_EdgeVector;
		//找正确的内边
		for (std::vector<Edge*>::size_type j = 0; j != EachInner_EdgeVector.size(); j++)
		{
			Edge *EachEdge;
			EachEdge = EachInner_EdgeVector[j];
			if (IsCircleEdgeComplete(EachEdge) == 0)
			{
				NoComplete_EdgeVector.push_back(EachEdge);
			}
		}
		//找顶面的下一个邻面
		for (std::vector<Edge*>::size_type j = 0; j != NoComplete_EdgeVector.size(); j++)
		{
			Edge *EachEdge;
			EachEdge = NoComplete_EdgeVector[j];
			std::vector<Face*>Temp_FaceVector;
			Temp_FaceVector = EachEdge->GetFaces();
			for (std::vector<Face*>::size_type t = 0; t != Temp_FaceVector.size(); t++)
			{
				Face *TempFace;
				TempFace = Temp_FaceVector[t];
				if (TempFace == EachFace)
				{
					continue;
				}
				double Angle; std::vector<Edge*>CorEdge;
				GetEdge_From_TwoFaces(EachFace, TempFace, CorEdge);
				get_FaceAngle(EachFace, TempFace, CorEdge[0], Angle);
				Angle = Angle / PI * 180;

				if (Angle>220 && Angle<230)//这里是找倒角面
				{
					if (Is_Face_in_lpFace(TempFace, Feature->RightFaceVector) == -1)
					{
						Feature->RightFaceVector.push_back(TempFace);
					}
				}
				else if (Angle>265 && Angle<275)//这里是不存在倒角面，直接找侧面
				{
					if (Is_Face_in_lpFace(TempFace, Feature->SideFaceVector) == -1)
					{
						Feature->SideFaceVector.push_back(TempFace);
					}
				}
			}
		}
		//这里找一下侧面，也就是存在倒角面的情况
		if (Feature->SideFaceVector.size() == 0)
		{
			for (std::vector<Edge*>::size_type j = 0; j != Feature->RightFaceVector.size(); j++)
			{
				Face *EachRightFace;
				EachRightFace = Feature->RightFaceVector[j];
				std::vector<Face*>Side_FaceVector;
				get_Adjacent_Faces(EachRightFace, Side_FaceVector);
				for (std::vector<Edge*>::size_type t = 0; t != Side_FaceVector.size(); t++)
				{
					Face *EachSideFace;
					EachSideFace = Side_FaceVector[t];
					if (EachSideFace != EachFace&&Is_Face_in_lpFace(EachSideFace, Feature->RightFaceVector) == -1
						&& Is_Face_in_lpFace(EachSideFace, Feature->SideFaceVector) == -1)
					{
						double Angle; std::vector<Edge*>CorEdge;
						GetEdge_From_TwoFaces(EachRightFace, EachSideFace, CorEdge);
						get_FaceAngle(EachRightFace, EachSideFace, CorEdge[0], Angle);
						Angle = Angle / PI * 180;

						if (Angle>220 && Angle<230)
						{
							Feature->SideFaceVector.push_back(EachSideFace);
						}
					}
				}
			}

		}
		//找背面
		for (std::vector<Edge*>::size_type j = 0; j != Feature->SideFaceVector.size(); j++)
		{
			Face *EachSideFace;
			EachSideFace = Feature->SideFaceVector[j];
			std::vector<Face*>Bottom_FaceVector;
			get_Adjacent_Faces(EachSideFace, Bottom_FaceVector);
			for (std::vector<Edge*>::size_type t = 0; t != Bottom_FaceVector.size(); t++)
			{
				Face *EachBottomFace;
				EachBottomFace = Bottom_FaceVector[t];
				if (EachBottomFace != EachFace&&Is_Face_in_lpFace(EachBottomFace, Feature->RightFaceVector) == -1
					&& Is_Face_in_lpFace(EachBottomFace, Feature->BottomFaceVector) == -1
					&& Is_Face_in_lpFace(EachBottomFace, Feature->SideFaceVector) == -1)
				{
					Feature->BottomFaceVector.push_back(EachBottomFace);
				}
			}
		}

		Feature_PassGroove.push_back(Feature);

	}
	//MT_delete_progress_bar(&aa);//删除进度条
	//UF_unload_library(library_name);
}
//构建主轴回转规则筋
void CreateDirectionRibFeature(std::vector<Face*>SealFace_DirectionRib, std::vector<DirectionRib*>&Feature_DirectionRib)
{

	int num0 = SealFace_DirectionRib.size() - 1;
	int NowNum = 0;
	//===============================DEFINE PROGRESS END===================================================================
	for (std::vector<Face*>::size_type i = 0; i != SealFace_DirectionRib.size(); i++)
	{
		//MT_set_progress_pos(&aa, NowNum++);
		UF_UI_set_status("筋特征");
		Face *EachFace;
		EachFace = SealFace_DirectionRib[i];
		std::vector<Face*>EachSide_FaceVector;
		get_Adjacent_Faces(EachFace, EachSide_FaceVector);

		DirectionRib *Feature = new DirectionRib;
		Feature->TopFaceVector.push_back(EachFace);

		//这里找侧面
		for (std::vector<Face*>::size_type j = 0; j != EachSide_FaceVector.size(); j++)
		{
			Face *EachSideFace;
			EachSideFace = EachSide_FaceVector[j];

			double Angle; std::vector<Edge*>CorEdge;
			GetEdge_From_TwoFaces(EachFace, EachSideFace, CorEdge);
			get_FaceAngle(EachFace, EachSideFace, CorEdge[0], Angle);
			Angle = Angle / PI * 180;
			double SideRad;
			get_face_maxRad(EachSideFace, SideRad);

			if (Angle<180 && SideRad<8 && Is_Face_in_lpFace(EachSideFace, Feature->LimitFaceVector) == -1) //这里找到的是正确的sideface
			{
				Feature->LimitFaceVector.push_back(EachSideFace);

			}
			else if (Angle>180 && SideRad<8 && Is_Face_in_lpFace(EachSideFace, Feature->BottomCornerFaceVector) == -1) //侧面约束面
			{
				Feature->BottomCornerFaceVector.push_back(EachSideFace);
			}
		}

		if (Feature->BottomCornerFaceVector.size() != 0 && Feature->LimitFaceVector.size() != 0) //底角面不为空
		{
			Feature_DirectionRib.push_back(Feature);
		}
	}
}

//--------------------------------------------
void DirectionRibRecognition(std::vector<Face*>AllFaces, std::vector<Face*>&SealFace_DirectionRib)
{
	//===============================DEFINE PROGRESS Begin===================================================================

	std::vector<Face*>SealFacesVector;
	for (std::vector<Face*>::size_type i = 0; i != AllFaces.size(); i++)
	{
		Face *EachFace;
		EachFace = AllFaces[i];
		if (EachFace->SolidFaceType() == Face::FaceTypeCylindrical || EachFace->SolidFaceType() == Face::FaceTypeConical)
		{
			int type = 0;       //判断面类型
			int norm_dir = 0;   //1=外R，-1=内R
			double point[3];  //轴中心 点
			double dir[3];    //轴方向
			double box[6];    //极点坐标
			double radius;    //半径 圆锥=最小半径 + 最大半径 /2
			double rad_data;
			UF_MODL_ask_face_data(EachFace->Tag(), &type, point, dir, box, &radius, &rad_data, &norm_dir);
			std::vector<Edge*>Each_EdgeVector;
			Each_EdgeVector = EachFace->GetEdges();
			double EdgeNum = Each_EdgeVector.size();
			if (norm_dir == 1 && radius>50 && EdgeNum == 4)
			{
				//UF_DISP_set_highlight(EachFace->Tag(),1);
				SealFacesVector.push_back(EachFace);
			}
		}
		else if (EachFace->SolidFaceType() == Face::FaceTypeSurfaceOfRevolution)
		{
			bool Flag = 1; double Rad = 0;
			std::vector<Edge*>EachFace_EdgeVector;
			EachFace_EdgeVector = EachFace->GetEdges();
			for (std::vector<Edge*>::size_type j = 0; j != EachFace_EdgeVector.size(); j++)
			{
				double Length;
				Length = EachFace_EdgeVector[j]->GetLength();
				if (Length>200)
				{
					Flag = 0;
					continue;
				}
			}
			get_face_maxRad(EachFace, Rad);
			std::vector<Edge*>Each_EdgeVector;
			Each_EdgeVector = EachFace->GetEdges();
			double EdgeNum = Each_EdgeVector.size();
			if (Flag&&Rad>50 && EdgeNum == 4)
			{
				//UF_DISP_set_highlight(EachFace->Tag(),1);
				SealFacesVector.push_back(EachFace);
			}
		}
	}

	int num0 = SealFacesVector.size() - 1;
	int NowNum = 0;

	for (std::vector<Face*>::size_type i = 0; i != SealFacesVector.size(); i++)
	{

		UF_UI_set_status("主轴规则回转筋特征识别");
		bool Flag = 1; int BossLimitFaceNum = 0; int SideFaceNum = 0;
		Face *EachFace;
		EachFace = SealFacesVector[i];
		std::vector<Face*>EachAd_FaceVector;
		get_External_Adjacent_Faces(EachFace, EachAd_FaceVector);
		for (std::vector<Face*>::size_type j = 0; j != EachAd_FaceVector.size(); j++)
		{
			Face *OtherFace;
			OtherFace = EachAd_FaceVector[j];

			if (OtherFace->SolidFaceType() == Face::FaceTypeSurfaceOfRevolution)
			{
				double Rad;
				get_face_maxRad(OtherFace, Rad);
				if (Rad<10)//说明是直接和凸台相接，或是筋侧面
				{
					double Angle; std::vector<Edge*>CorEdge;
					GetEdge_From_TwoFaces(EachFace, OtherFace, CorEdge);
					get_FaceAngle(EachFace, OtherFace, CorEdge[0], Angle);
					Angle = Angle / PI * 180;
					if (Angle>180 && Angle<270)
					{
						SideFaceNum++;
					}
				}
			}
			else if (OtherFace->SolidFaceType() != Face::FaceTypeCylindrical&&OtherFace->SolidFaceType() != Face::FaceTypeConical
				&&OtherFace->SolidFaceType() != Face::FaceTypePlanar&&OtherFace->SolidFaceType() != Face::FaceTypeSurfaceOfRevolution)
			{
				double Rad;
				get_face_maxRad(OtherFace, Rad);
				if (Rad<10)//说明是直接和凸台相接，或是筋侧面
				{
					double Angle; std::vector<Edge*>CorEdge;
					GetEdge_From_TwoFaces(EachFace, OtherFace, CorEdge);
					get_FaceAngle(EachFace, OtherFace, CorEdge[0], Angle);
					Angle = Angle / PI * 180;
					if (Angle>120 && Angle<170)
					{
						BossLimitFaceNum++;
					}
				}
			}
		}
		if (SideFaceNum>1 && BossLimitFaceNum>1 && Is_Face_in_lpFace(EachFace, SealFace_DirectionRib) == -1)
		{
			//UF_DISP_set_highlight(EachFace->Tag(),1);
			SealFace_DirectionRib.push_back(EachFace);
		}
	}

}

//轮廓特征识别20230203-mql
//外轮廓特征，内轮廓特征：没有凹连接
//环特征三个零件中只有一处，暂时定义为平面和（柱面/锥面）相邻组成的环
void OutlineRrecognition(std::vector<Face*>AllFaces, Face *Begin_Face, Face* BottomPlaneFace, Face* TopPlaneFace,
	std::vector<Face*>&SeelFaces_OutlineVector, std::vector<Face*>&SeelFaces_OutlineVector1)
{

	int num0 = AllFaces.size() - 1;
	//MT_set_progress_range(&aa, 0, num0);
	int NowNum = 0;
	//===============================DEFINE PROGRESS END===================================================================
	//std::vector<Face*>Corner_FaceVector;
	std::vector<Face*>SeedFaces;
	SeedFaces.clear();
	Vector3d _Approach_Normal;
	get_MainNormal_fr_plane(Begin_Face, _Approach_Normal);
	for (std::vector<Face*>::size_type i = 0; i != AllFaces.size(); i++)
	{
		/*MT_set_progress_pos(&aa, NowNum++);
		UF_UI_set_status("轮廓特征识别");*/
		Face* Each_Face;
		Each_Face = AllFaces[i];

		if (Each_Face->SolidFaceType() == Face::FaceTypeSurfaceOfRevolution)
		{
			double Rad;
			get_face_maxRad(Each_Face, Rad);
			std::vector<Edge*>EachFace_EdgeVector;
			EachFace_EdgeVector = Each_Face->GetEdges();
			if (Rad<30 && EachFace_EdgeVector.size()>13)
			{
				SeelFaces_OutlineVector.push_back(Each_Face);
				//UF_DISP_set_highlight(Each_Face->Tag(),1);
			}

		}
		else if (Each_Face->SolidFaceType() == Face::FaceTypeCylindrical || Each_Face->SolidFaceType() == Face::FaceTypeConical)
		{
			int type = 0;       //判断面类型
			int norm_dir = 0;   //外R1，内R-1
			double point[3];  //轴中心 点
			double dir[3];    //轴方向
			double box[6];    //极点坐标
			double radius;    //半径 圆锥=最小半径 + 最大半径 /2
			double rad_data;
			UF_MODL_ask_face_data(Each_Face->Tag(), &type, point, dir, box, &radius, &rad_data, &norm_dir); // 分析面
			if (radius >200 && norm_dir == -1)
			{
				int num = Get_FullCircle_Num(Each_Face, _Approach_Normal);
				if (num>0)
				{
					SeedFaces.push_back(Each_Face);
					std::vector<Face*> OuterAdjacentFaces;
					get_External_Adjacent_Faces(Each_Face, OuterAdjacentFaces);

					bool IsTopFace = true;
					for (std::vector<Face*>::size_type k = 0; k != OuterAdjacentFaces.size(); k++)
					{
						Face* EachOutFace = OuterAdjacentFaces[k];
						if (EachOutFace->Tag() == TopPlaneFace->Tag() || EachOutFace->Tag() == BottomPlaneFace->Tag())
						{
							IsTopFace = false;
							break;
						}
						else
						{
							if (EachOutFace->SolidFaceType() == Face::FaceTypeCylindrical || EachOutFace->SolidFaceType() == Face::FaceTypeConical
								|| EachOutFace->SolidFaceType() == Face::FaceTypeSurfaceOfRevolution)
							{
								std::vector<Edge*> EdgeVector;
								get_pEdge_fr_fafa(Each_Face, EachOutFace, EdgeVector);

								double angle;
								get_FaceAngle(Each_Face, EachOutFace, EdgeVector[0], angle);
								angle = angle / PI * 180;

								if (angle < 180)
								{
									IsTopFace = false;
									break;
								}
							}
						}
					}

					if (IsTopFace)
					{
						SeelFaces_OutlineVector1.push_back(Each_Face);
					}
				}
			}
		}
	}
}

//创建轮廓特征
void CreateOutlineFeature(Face *Begin_Face, std::vector<Face*>SeelFaces_OutlineVector, std::vector<Face*>&SeelFaces_OutlineVector1,
	std::vector<Outline*>&Feature_OutlineVector, std::vector<Outline*>&Feature_OutlineVector1)
{

	int num0 = SeelFaces_OutlineVector.size() + SeelFaces_OutlineVector1.size();
	//MT_set_progress_range(&aa, 0, num0);

	//==============================DEFINE PROGRESS END=================================================================
	Vector3d _Approach_Normal;
	get_MainNormal_fr_plane(Begin_Face, _Approach_Normal);
	std::vector<Face*>CornerFaceVector;
	for (std::vector<Face*>::size_type i = 0; i != SeelFaces_OutlineVector.size(); i++)
	{
		/*	MT_set_progress_pos(&aa, i);
		UF_UI_set_status("轮廓特征");*/
		Face *EachFace;
		EachFace = SeelFaces_OutlineVector[i];

		if (Is_Face_in_lpFace(EachFace, CornerFaceVector) != -1)
		{
			continue;
		}
		CornerFaceVector.push_back(EachFace);
		std::vector<Face*>EachAd_FaceVector;
		get_External_Adjacent_Faces(EachFace, EachAd_FaceVector);

		Outline *Feature = new Outline;
		Feature->BottomCornerFaceVector.push_back(EachFace);
		for (std::vector<Face*>::size_type j = 0; j != EachAd_FaceVector.size(); j++)
		{


			Face *EachAdFace;
			EachAdFace = EachAd_FaceVector[j];

			if (EachAdFace->SolidFaceType() == Face::FaceTypePlanar&&Is_Face_in_lpFace(EachAdFace, Feature->PlanerFaceVector) == -1)
			{
				Feature->PlanerFaceVector.push_back(EachAdFace);
			}
			else if (EachAdFace->SolidFaceType() == Face::FaceTypeConical&&Is_Face_in_lpFace(EachAdFace, Feature->ConicalFaceVector) == -1)
			{
				std::vector<Edge *>CorEdge;
				GetEdge_From_TwoFaces(EachAdFace, EachFace, CorEdge);
				double Length = CorEdge[0]->GetLength();
				if (Length<100)
				{
					Feature->ConicalFaceVector.push_back(EachAdFace);
				}

			}
		}
		//这里把另外一个底角面也输入
		if (Feature->PlanerFaceVector.size() != 0)
		{
			std::vector<Face*>OnePlanerAdFaceVector;
			get_External_Adjacent_Faces(Feature->PlanerFaceVector[0], OnePlanerAdFaceVector);
			for (std::vector<Face*>::size_type t = 0; t != OnePlanerAdFaceVector.size(); t++)
			{
				if (OnePlanerAdFaceVector[t]->SolidFaceType() == Face::FaceTypeSurfaceOfRevolution)
				{
					double Rad;
					get_face_maxRad(OnePlanerAdFaceVector[t], Rad);
					std::vector<Edge*>EachFace_EdgeVector;
					EachFace_EdgeVector = OnePlanerAdFaceVector[t]->GetEdges();
					if (Rad<30 && EachFace_EdgeVector.size()>13 && OnePlanerAdFaceVector[t] != EachFace)
					{
						CornerFaceVector.push_back(OnePlanerAdFaceVector[t]);
						Feature->BottomCornerFaceVector.push_back(OnePlanerAdFaceVector[t]);
					}
				}
			}
		}

		Feature_OutlineVector.push_back(Feature);
	}

	num0 = SeelFaces_OutlineVector.size() - 1;

	for (std::vector<Face*>::size_type i = 0; i != SeelFaces_OutlineVector1.size(); i++)
	{
		//MT_set_progress_pos(&aa, i);
		UF_UI_set_status("轮廓特征");
		Face *EachFace;
		EachFace = SeelFaces_OutlineVector1[i];
		std::vector<Face*>EachAd_FaceVector;
		get_External_Adjacent_Faces(EachFace, EachAd_FaceVector);

		Outline *Feature = new Outline;
		Feature->TopFaceVector.push_back(EachFace);

		for (std::vector<Face*>::size_type j = 0; j != EachAd_FaceVector.size(); j++)
		{


			Face *EachAdFace;
			EachAdFace = EachAd_FaceVector[j];

			if (EachAdFace->SolidFaceType() == Face::FaceTypePlanar || EachAdFace->SolidFaceType() == Face::FaceTypeConical ||
				EachAdFace->SolidFaceType() == Face::FaceTypeCylindrical || EachAdFace->SolidFaceType() == Face::FaceTypeParametric)
			{
				int num = Get_FullCircle_Num(EachAdFace, _Approach_Normal);
				if (num>0 && Is_Face_in_lpFace(EachAdFace, Feature->TopFaceVector) == -1)
				{
					Feature->SideFaceVector.push_back(EachAdFace);
				}
				else
				{
					Feature->RightFaceVector.push_back(EachAdFace);
				}
			}
			else if (EachAdFace->SolidFaceType() == Face::FaceTypeSurfaceOfRevolution)
			{
				int num = Get_FullCircle_Num(EachAdFace, _Approach_Normal);
				if (num>0)
				{
					Feature->BottomCornerFaceVector.push_back(EachAdFace);
				}
			}
		}

		//找侧面
		if (Feature->RightFaceVector.size() != 0)
		{
			for (std::vector<Face*>::size_type k = 0; k != Feature->RightFaceVector.size(); k++)
			{
				Face* EachRightFace = Feature->RightFaceVector[k];
				std::vector<Face*> RightAdjacentFaces;
				get_External_Adjacent_Faces(EachRightFace, RightAdjacentFaces);
				for (std::vector<Face*>::size_type t = 0; t != RightAdjacentFaces.size(); t++)
				{
					Face* EachAdjFace = RightAdjacentFaces[t];
					if (Is_Face_in_lpFace(EachAdjFace, Feature->RightFaceVector) == -1 &&
						Is_Face_in_lpFace(EachAdjFace, Feature->TopFaceVector) == -1)
					{
						Feature->SideFaceVector.push_back(EachAdjFace);
					}
				}
			}
		}

		//找底角面
		if (Feature->SideFaceVector.size() != 0)
		{
			for (std::vector<Face*>::size_type k = 0; k != Feature->SideFaceVector.size(); k++)
			{
				Face* EachSideFace = Feature->SideFaceVector[k];
				std::vector<Face*> SideAdjacentFaces;
				get_External_Adjacent_Faces(EachSideFace, SideAdjacentFaces);
				for (std::vector<Face*>::size_type t = 0; t != SideAdjacentFaces.size(); t++)
				{
					Face* EachAdjFace = SideAdjacentFaces[t];
					if (Is_Face_in_lpFace(EachAdjFace, Feature->BottomCornerFaceVector) == -1 &&
						Is_Face_in_lpFace(EachAdjFace, Feature->SideFaceVector) == -1 &&
						Is_Face_in_lpFace(EachAdjFace, Feature->RightFaceVector) == -1 &&
						Is_Face_in_lpFace(EachAdjFace, Feature->TopFaceVector) == -1)
					{
						Feature->BottomCornerFaceVector.push_back(EachAdjFace);
					}
				}
			}
		}
		Feature_OutlineVector1.push_back(Feature);
		//uc1601("识别到轮廓特征+1",1);
	}

}

//20230419 曲面槽筋识别
void CreateHookFaceRibFeature(std::vector<Face*>SealFace_HookFaceRib, std::vector<HookFaceRib*>&Feature_HookFaceRib, std::vector<DirectionRib*>&Feature_DirectionRib, Vector3d NormalVector)
{

	class FaceAndAdEdge
	{
	public:
		Face *EachAdFace0;
		Edge *Edge0;
	};

	int num0 = SealFace_HookFaceRib.size() - 1;

	int NowNum = 0;
	//===============================DEFINE PROGRESS END===================================================================


	for (std::vector<Face*>::size_type i = 0; i != SealFace_HookFaceRib.size(); i++)
	{
		Face *EachFace;
		EachFace = SealFace_HookFaceRib[i];

		std::vector<FaceAndAdEdge*>Faces_Edges;
		std::vector<Face*>EachAdFaces;
		std::vector<Edge*>EachEdges;

		HookFaceRib *Feature = new HookFaceRib;
		Feature->TopFaceVector.push_back(EachFace);

		std::vector<Face*> AdjacentFaces;
		get_External_Adjacent_Faces(EachFace, AdjacentFaces);
		for (std::vector<Face*>::size_type j = 0; j != AdjacentFaces.size(); j++)
		{
			Face* EachAdjFace = AdjacentFaces[j];

			if (EachAdjFace->SolidFaceType() == Face::FaceTypeParametric)
			{
				Feature->SideFaceVector.push_back(EachAdjFace);
			}
			else if (EachAdjFace->SolidFaceType() == Face::FaceTypeBlending)
			{
				double Rad;
				get_face_maxRad(EachAdjFace, Rad);
				if (Rad>1.500) //凸关系，为侧面
				{
					Feature->SideFaceVector.push_back(EachAdjFace);
				}
				else//凹关系为限制面
				{
					Feature->LimitFaceVector.push_back(EachAdjFace);
				}

				//uf_list_p_t edge_list;
				//UF_MODL_ask_face_edges(EachFace->Tag(), &edge_list);

				////获取链表的数量
				//int count;
				//UF_MODL_ask_list_count(edge_list, &count);

				//for (int j = 0; j < count; j++)
				//{
				//	//获取链表里的tag
				//	tag_t EdgeTag = NULL_TAG;
				//	UF_MODL_ask_list_item(edge_list, j, &EdgeTag);
				//	//获取边的光顺性
				//	logical is_smooth;
				//	UF_MODL_ask_edge_smoothness(EdgeTag, 0, &is_smooth);

				//	if (is_smooth == true)
				//	{
				//		//边找?
				//		uf_list_p_t face_list;
				//		UF_MODL_ask_edge_faces(EdgeTag, &face_list);

				//		//获得链表数量
				//		int face_count;
				//		UF_MODL_ask_list_count(face_list, &face_count);
				//		for (int k = 0; k < face_count; k++)
				//		{
				//			//获取链表?的tag
				//			tag_t FaceTag = NULL_TAG;
				//			UF_MODL_ask_list_item(face_list, k, &FaceTag);

				//			if (EachFace->Tag() != FaceTag)
				//			{
				//				NXObjectManager ObjectManager;
				//				TaggedObject* pTaggedObject = ObjectManager.Get(FaceTag);
				//				Face* pFace = dynamic_cast<Face*>(pTaggedObject);
				//				if (pFace->SolidFaceType() == Face::FaceTypeBlending )
				//				{
				//					Feature->LimitFaceVector.push_back(EachAdjFace);//光顺为限制面
				//				}
				//			}
				//		}
				//	}					
				//}		
				//if (Is_Face_in_lpFace(EachAdjFace,Feature->LimitFaceVector)==-1)
				//{
				//	Feature->SideFaceVector.push_back(EachAdjFace);
				//}
			}
			else if (EachAdjFace->SolidFaceType() == Face::FaceTypeSurfaceOfRevolution)
			{
				if (Is_Face_in_lpFace(EachAdjFace, SealFace_HookFaceRib) == -1)
				{
					Feature->LimitFaceVector.push_back(EachAdjFace);
				}
			}
			else if (EachAdjFace->SolidFaceType() == Face::FaceTypeCylindrical&&
				Is_Face_in_lpFace(EachAdjFace, SealFace_HookFaceRib) == -1 &&
				Is_Face_in_lpFace(EachAdjFace, Feature->LimitFaceVector) == -1)
			{
				int num = Get_FullCircle_Num2(EachAdjFace);
				if (num == 1)
				{
					Feature->LimitFaceVector.push_back(EachAdjFace);
				}
				else
				{
					Feature->SideFaceVector.push_back(EachAdjFace);
				}

			}
			else if (EachAdjFace->SolidFaceType() == Face::FaceTypePlanar&&
				Is_Face_in_lpFace(EachAdjFace, Feature->SideFaceVector) == -1)
			{
				EachEdges = EachAdjFace->GetEdges();
				if (EachEdges.size()>6)
				{
					Feature->LimitFaceVector.push_back(EachAdjFace);
				}
				else
				{
					Feature->SideFaceVector.push_back(EachAdjFace);
				}
			}
		}
		Feature_HookFaceRib.push_back(Feature);
	}

}

