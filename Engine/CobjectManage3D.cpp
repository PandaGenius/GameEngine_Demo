#include "Engine.h"

namespace U3D
{
	QuadTree::QuadTree()
	{
		m_objects.clear();
		for (int i = 0; i<4; i++)
		{
			child[i] = NULL;
		}
	}

	QuadTree::~QuadTree()
	{
		for (int i = 0; i<4; i++)
		{
			if (child[i])
			{
				delete child[i];
				child[i] = NULL;
			}
		}
	}


void QuadTree::create(list<Cobject *>&objs, int maxBranch)
{
	m_objects.clear();

	if (objs.size()>maxBranch)
	{
		Vector3D Max(-99999.0f, -99999.0f, -99999.0f);
		Vector3D Min(99999.0f, 99999.0f, 99999.0f);
		m_objects.insert(m_objects.begin(), objs.begin(), objs.end());
		for (auto iter = m_objects.begin(); iter != m_objects.end(); iter++)
		{
			GLAABB3D &aabb = (*iter)->aabbHit;
			if (Max.x < aabb.m_vcMax.x)
				Max.x = aabb.m_vcMax.x;

			if (Max.y < aabb.m_vcMax.y)
				Max.y = aabb.m_vcMax.y;

			if (Max.z < aabb.m_vcMax.z)
				Max.z = aabb.m_vcMax.z;

			if (Min.x > aabb.m_vcMin.x)
				Min.x = aabb.m_vcMin.x;

			if (Min.y > aabb.m_vcMin.y)
				Min.y = aabb.m_vcMin.y;

			if (Min.z > aabb.m_vcMin.z)
				Min.z = aabb.m_vcMin.z;
		}
		m_boundAABB.Set(Min, Max);

		GLAABB3D aabbTemp[4];
		int iNum[4] = { 0,0,0,0 };
		float HalfX, HalfY, HalfZ;
		HalfX = (m_boundAABB.m_vcMax.x - m_boundAABB.m_vcMin.x) / 2;
		HalfY = (m_boundAABB.m_vcMax.y - m_boundAABB.m_vcMin.y) / 2;
		HalfZ = (m_boundAABB.m_vcMax.z - m_boundAABB.m_vcMin.z) / 2;

		Min.x = m_boundAABB.m_vcMin.x;
		Min.y = m_boundAABB.m_vcMin.y;
		Min.z = m_boundAABB.m_vcMin.z + HalfZ;

		Max.x = m_boundAABB.m_vcMax.x - HalfX;
		Max.y = m_boundAABB.m_vcMax.y;
		Max.z = m_boundAABB.m_vcMax.z;
		aabbTemp[0].Set(Min, Max);

		Min.x = m_boundAABB.m_vcMin.x + HalfX;
		Min.y = m_boundAABB.m_vcMin.y;
		Min.z = m_boundAABB.m_vcMin.z + HalfZ;

		Max.x = m_boundAABB.m_vcMax.x;
		Max.y = m_boundAABB.m_vcMax.y;
		Max.z = m_boundAABB.m_vcMax.z;
		aabbTemp[1].Set(Min, Max);

		Min.x = m_boundAABB.m_vcMin.x + HalfX;
		Min.y = m_boundAABB.m_vcMin.y;
		Min.z = m_boundAABB.m_vcMin.z;

		Max.x = m_boundAABB.m_vcMax.x;
		Max.y = m_boundAABB.m_vcMax.y;
		Max.z = m_boundAABB.m_vcMax.z - HalfZ;
		aabbTemp[2].Set(Min, Max);

		Min.x = m_boundAABB.m_vcMin.x;
		Min.y = m_boundAABB.m_vcMin.y;
		Min.z = m_boundAABB.m_vcMin.z;

		Max.x = m_boundAABB.m_vcMax.x - HalfX;
		Max.y = m_boundAABB.m_vcMax.y;
		Max.z = m_boundAABB.m_vcMax.z - HalfZ;
		aabbTemp[3].Set(Min, Max);

		list <Cobject*> objectsTemp[4];
		for (int j = 0; j < 4; j++)
		{
			for (auto iter = objs.begin(); iter != objs.end(); iter++)
			{
				GLAABB3D &aabb = (*iter)->aabbHit;
				if (aabbTemp[j].IsPointIn(aabb.m_vcCenter))
				{
					objectsTemp[j].push_back((*iter));
					iNum[j]++;
				}
			}
			if (iNum[j])
			{
				child[j] = new QuadTree();
				child[j]->create(objectsTemp[j], maxBranch);
			}
		}
	}
	else
	{
		Vector3D Max(-99999.0f, -99999.0f, -99999.0f);
		Vector3D Min(99999.0f, 99999.0f, 99999.0f);
		m_objects.insert(m_objects.begin(), objs.begin(), objs.end());
		for (auto iter = objs.begin(); iter != objs.end(); iter++)
		{
			GLAABB3D &aabb = (*iter)->aabbHit;
			if (Max.x < aabb.m_vcMax.x)
				Max.x = aabb.m_vcMax.x;

			if (Max.y < aabb.m_vcMax.y)
				Max.y = aabb.m_vcMax.y;

			if (Max.z < aabb.m_vcMax.z)
				Max.z = aabb.m_vcMax.z;

			if (Min.x > aabb.m_vcMin.x)
				Min.x = aabb.m_vcMin.x;

			if (Min.y > aabb.m_vcMin.y)
				Min.y = aabb.m_vcMin.y;

			if (Min.z > aabb.m_vcMin.z)
				Min.z = aabb.m_vcMin.z;
		}
		m_boundAABB.Set(Min, Max);
	}

	m_color = sColor((float)rand() / 255, (float)rand() / 255, (float)rand() / 255, 1);
}


//如果AABB在视域体内  就直接压入visible
//如果AABB在视域体外  就直接抛出
//如果AABB和视域体相交 就判断有没有子节点，有子节点就递归，没有就直接压入visible

void CobjectManage::cullQuadNode(QuadTree *pNode, GLPlane *pPlanes)
{
	if (!pNode)
		return;
	
	//Gizmo::drawAABB3D(pNode->m_boundAABB, sColor(0.5, 0.5,0,0.2f));

	int flag = pNode->m_boundAABB.Cull(pPlanes, 6);
	if (flag == VSCULLED)
		return;
	if (flag == VSCONTAIN)
	{
		m_visibles.insert(m_visibles.end(), pNode->m_objects.begin(), pNode->m_objects.end());
		return;
	}

	//裁剪
	int iEmptyChild = 0;
	for (int i = 0; i < 4; i++)
	{
		if (!pNode->child[i])
			iEmptyChild++;
		else
			cullQuadNode(pNode->child[i], pPlanes);
	}

	//递归到最后一层
	if (iEmptyChild == 4)
	{
		for (auto iter = pNode->m_objects.begin(); iter != pNode->m_objects.end(); iter++)
		{
			GLAABB3D &aabb = (*iter)->aabbHit;
			//处理具体的物体
			if (aabb.Cull(pPlanes, 6) != VSCULLED)
				m_visibles.push_back((*iter));
		}
	}

}


bool CobjectManage::seleteIt = false;
Vector3D CobjectManage::nowPos;
Vector3D CobjectManage::lastpos;
list<GLTrianglePlane> CobjectManage::wallVec;
list<GLTrianglePlane> CobjectManage::groundVec;


///////对象管理类//////////////////////////////////////////////////////////////
	CobjectManage::CobjectManage()
	{
	}

	float CobjectManage::getNowHei(float px, float pz)
	{
		if (groundVec.size() != 0)
		{
			GLTrianglePlane tri = *groundVec.begin();
			if (fabs(tri.m_vcN.y) < 0.05)
			{
				float maxH = -9999;
				if (maxH < tri.m_v0.y)
				{
					maxH = tri.m_v0.y;
				}
				if (maxH < tri.m_v1.y)
				{
					maxH = tri.m_v1.y;
				}
				if (maxH < tri.m_v2.y)
				{
					maxH = tri.m_v2.y;
				}
				return maxH;
			}
			return (-tri.m_vcN.z*(pz - tri.m_v0.z) - tri.m_vcN.x*(px - tri.m_v0.x)) / tri.m_vcN.y + tri.m_v0.y;//点在三角面上的位置
		}
	}


	void CobjectManage::buildCollider(Cobject *player)
	{
		 Vector3D hitPos;
		 Vector3D hit;
		 float newX = 0, newY = 0, newZ = 0;


			bool yaoP = false; //要偏移吗？
			GLTrianglePlane triPlane; //最近三角面
			wallVec.clear();
			groundVec.clear();

			//碰撞
			GLSphere playerSphere = player->sphereHit;
			playerSphere.m_center += player->getOffsetPos();

			//////////////////////////////////////////////////////////////////////////
			list <Cobject*>::iterator iter_tri;//所有可见物体的迭代器
			for (iter_tri = m_visibles.begin(); iter_tri != m_visibles.end(); iter_tri++)
			{
				if ((*iter_tri)->getObjectType() == 1)
					continue;
				else if ((*iter_tri)->getObjectType() == -1)
					continue; 
				else if(strcmp((*iter_tri)->getName(), "地形") == 0)
				{
					Vector3D point[4];
					((CTerrain*)(*iter_tri))->getVertex(playerSphere.m_center.x, playerSphere.m_center.z, point);
					
					GLTrianglePlane temp[2];
					temp[0].set(point[0], point[2], point[1]);
					temp[1].set(point[1], point[2], point[3]);

					for (int i = 0; i < 2; i++)
					{
						groundVec.push_back(temp[i]);
					}
				}
				
///////////////和建筑物的碰撞/////////////////////////////////////////////////////////
				Vector3D _my, _other, _add;
				_my = player->getPosition();
				_other = (*iter_tri)->getPosition();
				_add = _my - _other;
				float _dist = fabs(_add.length());
				
				if (_dist < 3000)
				{
					if (strcmp((*iter_tri)->getName(), "NPC")==0&&_dist<600)
					{
							Vector3D _3DPos = (*iter_tri)->getPosition();
							_3DPos.y += 260;
							Vector3D _2DPos = Camera::getInstance()->_3DP_TO_2DP(_3DPos);
							CEffects::getInstance()->withNpcDialog(_2DPos.x, _2DPos.y, 450,300);
					}
					else if (strcmp((*iter_tri)->getName(), "矿山")==0&&_dist < 1000)
					{
							if (CResouceManage::getInstance()->findResouce("石斧") && CResouceManage::getInstance()->findResouce("火把"))
							{
								player->colliderInside((*iter_tri));
							}
							else
							{
								CEffects::getInstance()->offLimits(640.0f, 480.0f);
								yaoP = true;
								goto HERE;
							}
					}
					else if (strcmp((*iter_tri)->getName(), "飞船") == 0 && _dist<800)
					{
						player->colliderInside((*iter_tri));
					}
					else if (strcmp((*iter_tri)->getName(), "小屋") == 0 && _dist<480)
					{
						if (CEffects::getInstance()->pickupLoad("-晚安2333..."))
						{
							CPlateForm::getInstance()->setEnvironment(DAYTIME);
						}
					}
					else 
					{
						if (strcmp((*iter_tri)->getName(), "异形狼人") != 0)
							if (_dist < 500)
								player->colliderInside((*iter_tri));
					}
					goto ISCONTINUE;
				}
				else
				{
				ISCONTINUE:
					if (strcmp((*iter_tri)->getName(), "棕榈") == 0 ||
						strcmp((*iter_tri)->getName(), "松树") == 0 ||
						strcmp((*iter_tri)->getName(), "榆树") == 0 ||
						strcmp((*iter_tri)->getName(), "苹果树") == 0)
					{
						if (Collider::Intersects(player->aabbStop, (*iter_tri)->aabbStop))
						{
							yaoP = true;
							goto HERE;
						}
						continue;
					}
					else if (strcmp((*iter_tri)->getName(), "天空盒") == 0)
						continue;
					else if (strcmp((*iter_tri)->getName(), "水") == 0)
						continue;
					else if (strcmp((*iter_tri)->getName(), "鱼") == 0)
						continue;
					else if (strcmp((*iter_tri)->getName(), "飞船") == 0)
						continue;
					else if (strcmp((*iter_tri)->getName(), "异形狼人") == 0)
						continue;
					else if (strcmp((*iter_tri)->getName(), "一支箭") == 0)
						continue;
					else if (strcmp((*iter_tri)->getName(), "篝火") == 0)
						continue;
				}

				if (!Collider::Intersects(playerSphere, (*iter_tri)->sphereHit))
				{
					continue;
				}

				Cobject *pMesh;
				pMesh = (*iter_tri);
				aiScene * scene = pMesh->GetScene();

				if (scene != NULL)
				{
					for (unsigned int n = 0; n < scene->mNumMeshes; ++n)
					{
						aiMesh* ai_mesh = scene->mMeshes[n];
						aiVector3D _v0;
						aiVector3D _v1;
						aiVector3D _v2;

						for (unsigned int i = 0; i < ai_mesh->mNumFaces; ++i)
						{
							/*char zzz[256];
							sprintf(zzz, "名字:%s,第:%d网格,总面数:%d\n", (*iter_tri)->getName(),n,ai_mesh->mNumFaces);
							OutputDebugStringA(zzz);*/

							int aaa = ai_mesh->mFaces[i].mIndices[0];
							int bbb = ai_mesh->mFaces[i].mIndices[1];
							int ccc = ai_mesh->mFaces[i].mIndices[2];
							_v0 = ai_mesh->mVertices[aaa];
							_v1 = ai_mesh->mVertices[bbb];
							_v2 = ai_mesh->mVertices[ccc];

							Vector3D v0;
							Vector3D v1;
							Vector3D v2;

							v0.x = _v0.x; v0.y = _v0.y; v0.z = _v0.z;
							v1.x = _v1.x; v1.y = _v1.y; v1.z = _v1.z;
							v2.x = _v2.x; v2.y = _v2.y; v2.z = _v2.z;

							v0 = Vec3TransformCoord((*iter_tri)->world_matrix, v0);
							v1 = Vec3TransformCoord((*iter_tri)->world_matrix, v1);
							v2 = Vec3TransformCoord((*iter_tri)->world_matrix, v2);
							triPlane.set(v0, v1, v2);

							if (Collider::Intersects(playerSphere, triPlane))
							{
								//if (Collider::Intersects(playerSphere, triPlane))
								float maxH = triPlane.m_v0.y > triPlane.m_v1.y ? triPlane.m_v0.y : triPlane.m_v1.y;
								maxH = maxH > triPlane.m_v2.y ? maxH : triPlane.m_v2.y;

								float minH = triPlane.m_v0.y < triPlane.m_v1.y ? triPlane.m_v0.y : triPlane.m_v1.y;
								minH = minH < triPlane.m_v2.y ? minH : triPlane.m_v2.y;

								Vector3D m = triPlane.m_vcN;
								Vector3D l = Vector3D(0, 1, 0);

								float x = l.dot(m);
								float angle = acos((x*x) / m.length2q()) * 180 / GL_PI;

								if (angle < 85)
								{
									groundVec.push_front(triPlane);
								}

								else  if (angle > 85)
								{
									if (playerSphere.m_center.y - playerSphere.m_radius > maxH)
									{
										groundVec.push_back(triPlane);
									}
									else
										wallVec.push_front(triPlane);
								}

							}
						}
					}
				}
		
			}

			//m_visibles循环外面
			GLTrianglePlane *nearPlane = NULL;
			
			float distance = 999999999.0;
			for (auto iter = groundVec.begin(); iter != groundVec.end(); iter++)
			{
				GLRay3D playRay;
				playRay.Set(playerSphere.m_center, Vector3D(0, -1, 0)); 
				//Gizmo::drawRay(playRay, sColor(1, 0, 0, 1));
				if (Collider::Intersects(playRay,*iter,hit))//碰撞算法OK
				{
					float len = (playerSphere.m_center-hit).length();
					if (len < distance)
					{
						distance = len;
						hitPos = hit;
						nearPlane = &(*iter);
					}
				}
			}

			if (nearPlane != NULL)
			{
				for (auto iter = wallVec.begin(); iter != wallVec.end(); )
				{
					Vector3D maxVec = (*iter).m_v0.y > (*iter).m_v1.y ? (*iter).m_v0 : (*iter).m_v1;
					maxVec = maxVec.y > (*iter).m_v2.y ? maxVec : (*iter).m_v2;
					if (nearPlane->Classify(maxVec) != VSPLANAR)
						wallVec.erase(iter++);
					else
						iter++;
				}
			} 

			if (wallVec.size()==0)
			{
				newX = player->getPosition().x + player->getOffsetPos().x;
				newZ = player->getPosition().z + player->getOffsetPos().z;

				char temp[128];
				if (groundVec.size() == 0)	
					newY = player->getPosition().y + player->getOffsetPos().y;
				else						
					newY = hitPos.y;
			}
			else
			{
			HERE:
				if (!yaoP)
				{
 					newX = player->getPosition().x;
 					newZ = player->getPosition().z;
 					newY = player->getPosition().y;
				}
				else if (yaoP)
				{
					newX = player->getPosition().x-Camera::getInstance()->getLook().x*2;
					newY = player->getPosition().y;
 					newZ = player->getPosition().z- Camera::getInstance()->getLook().z*2;
				}
				
			} 
			player->setPosition(newX, newY+ player->getJumpHeight(), newZ);
		
		
		//glDisable(GL_LIGHTING);
		//glDisable(GL_TEXTURE_2D);

 		//for (auto iter = wallVec.begin(); iter != wallVec.end(); iter++)
 		//{
 		//	glColor4f(1,1, 0,0.3f);//建筑物的碰撞三角形是黄色
 		//	glBegin(GL_TRIANGLES);
 		//	glVertex3f((*iter).m_v0.x, (*iter).m_v0.y, (*iter).m_v0.z);
 		//	glVertex3f((*iter).m_v1.x, (*iter).m_v1.y, (*iter).m_v1.z);
 		//	glVertex3f((*iter).m_v2.x, (*iter).m_v2.y, (*iter).m_v2.z);
 		//	//glVertex3f(triPlane.m_V0.x, triPlane.m_V0.y, triPlane.m_V0.z);
 		//	glEnd();
 		//	glColor4f(1, 1, 1, 1);
 		//}
//// 
// 		for (auto iter = groundVec.begin();iter != groundVec.end();iter++)
// 		{
// 			glColor4f(1.0f,0,0,0.3f);//地面的碰撞三角形是black
// 			glBegin(GL_TRIANGLES);
// 			glVertex3f((*iter).m_v0.x, (*iter).m_v0.y, (*iter).m_v0.z);
// 			glVertex3f((*iter).m_v1.x, (*iter).m_v1.y, (*iter).m_v1.z);
// 			glVertex3f((*iter).m_v2.x, (*iter).m_v2.y, (*iter).m_v2.z);
// 			glEnd();
// 			glColor4f(1.0f,1.0f,1.0f,1.0f);
// 		}
	
			glColor4f(1, 1, 1, 1);
	}


	void CobjectManage::cameraCollider()
	{
		{
			GLTrianglePlane triPlane; //最近三角面
			Vector3D colliderVec;
			float distance = 9999 * 9999;
			caeraVec.clear();

			//碰撞
			GLLine3D cameraLine = Camera::getInstance()->getPlayToCameraLine();
			Vector3D  cameraPos = Camera::getInstance()->getPosition();

			bool isNear = false;
			Vector3D nearTerrain;
			//////////////////////////////////////////////////////////////////////////

			list <Cobject*>::iterator iter_tri;
			for (iter_tri = m_visibles.begin(); iter_tri != m_visibles.end(); iter_tri++)
			{
				if ((*iter_tri)->getObjectType()==1|| (*iter_tri)->getObjectType()==-1)
					continue;
				if (strcmp((*iter_tri)->getName(), "天空盒") == 0)
					continue;
				if (strcmp((*iter_tri)->getName(), "地形") == 0)
				{
					Vector3D point[4];
					((CTerrain*)(*iter_tri))->getVertex(cameraPos.x, cameraPos.z, point);
					GLTrianglePlane temp[2];
					temp[0].set(point[0], point[2], point[1]);
					temp[1].set(point[1], point[2], point[3]);

					nearTerrain = cameraPos;
					nearTerrain.y = ((CTerrain*)(*iter_tri))->getPixelHeight(cameraPos.x, cameraPos.z);

					for (int i = 0; i < 2; i++)
					{
						if (temp[i].Classify(cameraPos) == VSBACK)
						{
							float f = (cameraLine.m_vcOrig - nearTerrain).length2q();
							if (f < distance)
							{
								distance = f;
								if (nearTerrain.y > cameraLine.m_vcOrig.y)
								{
									nearTerrain = cameraLine.m_vcOrig - (cameraLine.m_vcOrig - nearTerrain).Normalize() * 50;
								}
								else
								{
									nearTerrain.y += 1;
								}
								colliderVec = nearTerrain;
								isNear = true;
							}
						}
					}
					continue;
				}

				if (strcmp((*iter_tri)->getName(), "水") == 0)
					continue;
				if (!Collider::Intersects((*iter_tri)->sphereHit, cameraLine.m_vcOrig, cameraLine.m_vcOrig + cameraLine.m_vcDir*cameraLine.m_len))
				{
					continue;
				}
				Cobject *pMesh;
				pMesh = (*iter_tri);
				aiScene * scene = pMesh->GetScene();

				for (unsigned int n = 0; n < scene->mNumMeshes; ++n)
				{
					aiMesh* ai_mesh = scene->mMeshes[n];
					aiVector3D _v0;
					aiVector3D _v1;
					aiVector3D _v2;
					for (unsigned int i = 0; i < ai_mesh->mNumFaces; ++i)
					{
						int aaa = ai_mesh->mFaces[i].mIndices[0];
						int bbb = ai_mesh->mFaces[i].mIndices[1];
						int ccc = ai_mesh->mFaces[i].mIndices[2];
						_v0 = ai_mesh->mVertices[aaa];
						_v1 = ai_mesh->mVertices[bbb];
						_v2 = ai_mesh->mVertices[ccc];

						Vector3D v0;
						Vector3D v1;
						Vector3D v2;
						v0.x = _v0.x; v0.y = _v0.y; v0.z = _v0.z;
						v1.x = _v1.x; v1.y = _v1.y; v1.z = _v1.z;
						v2.x = _v2.x; v2.y = _v2.y; v2.z = _v2.z;

						v0=Vec3TransformCoord((*iter_tri)->world_matrix,v0);
						v1=Vec3TransformCoord((*iter_tri)->world_matrix,v1);
						v2=Vec3TransformCoord((*iter_tri)->world_matrix,v2);

						triPlane.set(v0, v1, v2);
						Vector3D hit;

						if (isNear == false)
						{
							if (Collider::Intersects(cameraLine, triPlane, hit))
							{
								float f = (cameraLine.m_vcOrig - hit).length2q();
								if (f < distance)
								{
									distance = f;
									colliderVec = hit;
								}
							}
						}
						else
						{
							GLLine3D newNearLine;
							newNearLine.Set(cameraLine.m_vcOrig, colliderVec);
							if (Collider::Intersects(newNearLine, triPlane, hit))
							{
								float f = (newNearLine.m_vcOrig - hit).length2q();
								if (f < distance)
								{
									distance = f;
									colliderVec = hit;
								}
							}
						}
					}
				}
			}
			static int xxx = 0;
			if (!(colliderVec == Vector3D(0, 0, 0)))
			{
				xxx++;
				char str[255];
				sprintf(str, "%f,%f,%f\n", colliderVec.x, colliderVec.y, colliderVec.z);
				OutputDebugStringA(str);
				
				//GLTriangle cameraTriangle=caeraVec.front();
				//Vector3d cameraPoint;
				//Collider::Intersects(cameraRay, cameraTriangle, colliderVec);
				//colliderVec += cameraTriangle.m_vcN * 5;

				Camera::getInstance()->setPosition(colliderVec);
			}
		}
	}

	void CobjectManage::m_INSERT(list<Cobject *>&insertList, Cobject*obj, char *frontNmae, char*insertName)
	{
		for (auto iter= insertList.begin();iter!= insertList.end();iter++)
		{
			if (strcmp((*iter)->getName(), frontNmae)==0)
			{
				iter++;
				insertList.insert(iter, obj);
				return;
			}
		}

		auto iter = insertList.begin();
		if (iter != insertList.end())
			iter++;

		insertList.insert(iter, obj);
	}


	void CobjectManage::_update()
	{
		//CEffects::getInstance()->playBloodAnimate(640, 480, 200, 200);
		////************经典算法****************
		//////两两比较碰撞
		/*list<Cobject*>::iterator iter_a;
		list<Cobject*>::iterator iter_b;
		for (iter_a = m_visibles.begin(); iter_a != m_visibles.end(); iter_a++)
		{
			if ((*iter_a)->colliderEnable == false || (*iter_a)->visible == false)
				continue;
			iter_b = iter_a;
			iter_b++;
			if (iter_b == m_visibles.end())
				break;

			for (; iter_b != m_visibles.end(); iter_b++)
			{
				if ((*iter_b)->colliderEnable == false || (*iter_a)->colliderEnable == false||
					(*iter_a)->visible == false||(*iter_b)->visible == false)
					continue;
				if (strcmp((*iter_a)->getName(), "玩家") == 0 ||
					strcmp((*iter_b)->getName(), "玩家") == 0)
				{
					continue;
				}
				(*iter_a)->colliderWith(*iter_b);
				(*iter_b)->colliderWith(*iter_a);
			}
		}*/
		
		if (findObjects("一支箭") != NULL&&findObjects("异形狼人") != NULL)
		{
			list<Cobject*>arrow=*findObjects("一支箭");
			list<Cobject*>walf=*findObjects("异形狼人");
			list<Cobject*>::iterator iter_a ;
			list<Cobject*>::iterator iter_b;

			for (iter_a = arrow.begin(); iter_a != arrow.end(); iter_a++)
			{
				if ((*iter_a)->colliderEnable == false || (*iter_a)->visible == false)
					continue;

				for (iter_b= walf.begin(); iter_b != walf.end(); iter_b++)
				{
					if ((*iter_b)->colliderEnable == false||(*iter_b)->visible == false)
						continue;
					
					(*iter_a)->colliderWith(*iter_b);
					(*iter_b)->colliderWith(*iter_a);
				}
			}
		}

 		for (auto iter = objectList.begin(); iter != objectList.end();)
 		{
			if ((*iter)->isRelease == true)
 			{
				for (auto treeIter = objectTree[(*iter)->getName()].begin();treeIter != objectTree[(*iter)->getName()].end();)
				{
					if ((*treeIter)->currentNumber == (*iter)->currentNumber)		
					{objectTree[(*iter)->getName()].erase(treeIter++);break;}
					else	treeIter++;
				}
				delete (*iter);
 				objectList.erase(iter++);
 				updateCullMatRix();
 			}
			else if ((*iter)->isActivate==false)//没有激活就删掉指针，但不删地址
			{
				for (auto treeIter = objectTree[(*iter)->getName()].begin();treeIter != objectTree[(*iter)->getName()].end();)
				{
					if ((*treeIter)->currentNumber == (*iter)->currentNumber)
					{
						objectTree[(*iter)->getName()].erase(treeIter++);break;
					}
					else	treeIter++;
				}
				(*iter)->reset();
				objectList.erase(iter++);	
				updateCullMatRix();
			}
 			else
 			{
				(*iter)->update();
  				if (strcmp((*iter)->getName(),"玩家")==0)
  				{buildCollider((*iter));}

				(*iter)->ProcessMouse();
 				iter++;
 			}
 		}
	}

	static bool isPress=false;
	static bool inX = false;
	static bool inY = false;
	static bool inZ = false;
	
	void CobjectManage::_draw(float deltaTime)
	{
		m_visibles.clear();
		cullQuadNode(m_TreeRoot, Camera::getInstance()->getFrustrum());
		CPlateForm::getInstance()->initObjNum();

		list<Cobject*>iterPush;
		int pushNum = 0;
		for (auto iter = objectList.begin(); iter != objectList.end(); iter++)
		{
			if (strcmp((*iter)->getName(), "天空盒") == 0)
			{
				iterPush.push_front(*iter);
				++pushNum;
			}
			else if (strcmp((*iter)->getName(), "地形") == 0)
			{
				m_INSERT(iterPush, *iter, "天空盒", "地形");
				++pushNum;
			}
			else if (strcmp((*iter)->getName(), "水") == 0)
			{
				m_INSERT(iterPush, *iter, "地形", "水");
				++pushNum;
			}
			else if (strcmp((*iter)->getName(), "玩家") == 0)
			{
				iterPush.push_back(*iter);
				++pushNum;
			}
			if (pushNum>=4)
			{
				break;
			}
			/*	else if ((*iter)->objectType == 1)
				{
					if (CPlateForm::getInstance()->getEnvironment() == NIGHT)
					{
						iterPush.push_back((*iter));
					}
					if (strcmp((*iter)->getName(), "一支箭") == 0)
					{
						iterPush.push_back((*iter));
					}
				}*/
			
		}
		 
		m_visibles.insert(m_visibles.begin(), iterPush.begin(), iterPush.end());
		for (auto iter = m_visibles.begin(); iter != m_visibles.end(); iter++)
		{
				(*iter)->draw(deltaTime);
				if (CPlateForm::getInstance()->getGameMode() == EDITMODE)
				{
					CPlateForm::getInstance()->setObjNumber(CPlateForm::getInstance()->getObjNumber() + 1);
					Vector3D hitPoint;
					MouseData mouseData;
					float Xoffset = -(CPlateForm::getInstance()->offset.x)*0.5;
					float Yoffset = (CPlateForm::getInstance()->offset.y)*0.5;

					if (Input::getMouse(MouseCode::RButton, &mouseData))
						isPress = true;
					else
					{
						isPress = false;
						(*iter)->inXaxis = 0; (*iter)->inYaxis = 0; (*iter)->inZaxis = 0;
					}
					if (isPress)
					{
						GLRay3D temp = CPlateForm::getInstance()->godCamera->getMouseRay(mouseData.mousePos);
						//Gizmo::drawRay(temp, sColor(1, 0, 0, 1));

						//平移时候的操作
						if (CPlateForm::getInstance()->getAxisMode() == 1)
						{
							if (Collider::Intersects(temp, (*iter)->xAxis, hitPoint))
								(*iter)->inXaxis = 1;
							else if (Collider::Intersects(temp, (*iter)->yAxis, hitPoint))
								(*iter)->inYaxis = 1;
							else if (Collider::Intersects(temp, (*iter)->zAxis, hitPoint))
								(*iter)->inZaxis = 1;

							if (isPress && (*iter)->inXaxis)
								(*iter)->setPosition((*iter)->getPosition().x + Xoffset * 10, (*iter)->getPosition().y, (*iter)->getPosition().z);
							else if (isPress && (*iter)->inYaxis)
								(*iter)->setPosition((*iter)->getPosition().x, (*iter)->getPosition().y + Yoffset * 10, (*iter)->getPosition().z);
							else if (isPress && (*iter)->inZaxis)
								(*iter)->setPosition((*iter)->getPosition().x, (*iter)->getPosition().y, (*iter)->getPosition().z - Xoffset * 10);

							Gizmo::drawPoint(hitPoint, sColor(0, 1, 0, 1));
						}
						//缩放时候的操作
						else if (CPlateForm::getInstance()->getAxisMode() == 2)
						{
							float x = Xoffset / 20;
							float y = Yoffset / 20;
							if (Collider::Intersects(temp, (*iter)->xAxis, hitPoint))
							{
								(*iter)->setScale((*iter)->getScaleX() + x, (*iter)->getScaleY(), (*iter)->getScaleZ());
							}
							else if (Collider::Intersects(temp, (*iter)->yAxis, hitPoint))
							{
								(*iter)->setScale((*iter)->getScaleX(), (*iter)->getScaleY() + y, (*iter)->getScaleZ());
							}
							else if (Collider::Intersects(temp, (*iter)->zAxis, hitPoint))
							{
								(*iter)->setScale((*iter)->getScaleX(), (*iter)->getScaleY(), (*iter)->getScaleZ() + (-x));
							}
							Gizmo::drawPoint(hitPoint, sColor(0, 1, 0, 1));
						}

						//旋转时候的操作
						else if (CPlateForm::getInstance()->getAxisMode() == 3)
						{
							float x = Xoffset;
							float y = Yoffset;

							if (Collider::Intersects(temp, (*iter)->xAxis, hitPoint))
							{
								(*iter)->setAngle(Vector3D((*iter)->getAngle().x + (-y), (*iter)->getAngle().y, (*iter)->getAngle().z));
							}
							else if (Collider::Intersects(temp, (*iter)->yAxis, hitPoint))
							{
								(*iter)->setAngle(Vector3D((*iter)->getAngle().x, (*iter)->getAngle().y + x, (*iter)->getAngle().z));
							}
							else if (Collider::Intersects(temp, (*iter)->zAxis, hitPoint))
							{
								(*iter)->setAngle(Vector3D((*iter)->getAngle().x, (*iter)->getAngle().y, (*iter)->getAngle().z + y));
							}
							Gizmo::drawPoint(hitPoint, sColor(0, 1, 0, 1));

						}
					}
				}
			//更新四叉树AABB矩阵
			static int cullUpdateTime = 0;//120帧刷新一次剪裁树
			if (++cullUpdateTime %120 == 0)
			{
				updateCullMatRix();
				cullUpdateTime = 0;
			}
		}
}


void CobjectManage::updateCullMatRix()
{
	m_totalObjects.clear();
	m_totalObjects = objectList;
	for (auto iter = m_totalObjects.begin(); iter != m_totalObjects.end();)
	{
		int deleteNum = 0;
		if (strcmp((*iter)->getName(), "天空盒") == 0)
		{
			m_totalObjects.erase(iter++);
			++deleteNum;
		}
		else if (strcmp((*iter)->getName(), "地形") == 0)
		{
			m_totalObjects.erase(iter++);
			++deleteNum;
		}
		else if (strcmp((*iter)->getName(), "水") == 0)
		{
			m_totalObjects.erase(iter++);
			++deleteNum;
		}
		else
			iter++;

		if (deleteNum == 3)
			break;
	}

	for (auto iter = m_totalObjects.begin(); iter != m_totalObjects.end(); iter++)
	{
		Vector3D xx = (*iter)->getPosition();
		(*iter)->aabbHit.m_vcCenter = (*iter)->getPosition();
		(*iter)->aabbHit.Set((*iter)->aabbHit.length, (*iter)->aabbHit.width, (*iter)->aabbHit.height, (*iter)->aabbHit.m_vcCenter);
	}
	m_TreeRoot->create(m_totalObjects, 3);

}

	void CobjectManage::_drawDebug() 
	{
		for (auto iter = objectList.begin(); iter != objectList.end(); iter++)
		{
			(*iter)->drawDebug();
		}
	
	}

	void CobjectManage::addObject(Cobject*obj)
	{
		if (strcmp(obj->getName(), "") != 0)
		{
			objectTree[obj->getName()].push_back(obj);
		}
		obj->setParent((CNode*)(CScene*)this);
		objectList.push_back(obj);
	}

	void CobjectManage::addObject(char *name, Cobject*obj)
	{
		obj->setName(name);
		addObject(obj);
	}


	void CobjectManage::addObjectToFront(char *name, Cobject*obj)
	{
		obj->setName(name);
		if (strcmp(obj->getName(), "") != 0)
		{
			objectTree[obj->getName()].push_front(obj);
		}
		obj->setParent((CNode*)(CScene*)this);
		//objectList.push_front(obj);
		objectList.insert(objectList.begin(), obj);
	}


	void CobjectManage::addObject(char *front, char *name, Cobject *obj)
	{
		obj->setName(name);
	
		if (strcmp(obj->getName(), "") != 0)
		{
			objectTree[obj->getName()].push_back(obj);
		}
			for (auto iter = objectList.begin(); iter != objectList.end(); iter++)
			{
				if (strcmp((*iter)->getName(), front) == 0)
				{
					iter++;										//要往后加一位否则会插到前面
					objectList.insert(iter, obj);				//在找到的名字后面插入
					obj->setParent((CNode*)(CScene*)this);
					return;
				}

			}
		
		auto iter = objectList.begin();
		if(iter!= objectList.end())
			iter++;

		obj->setParent((CNode*)(CScene*)this);
		objectList.insert(iter, obj);		//找不到就压到第二个
	}


	void CobjectManage::removeObject(Cobject*obj)
	{
		if (strcmp(obj->getName(), "") != 0)//有名字
		{
			list<Cobject*>*objs = &objectTree[obj->getName()];
			objs->remove(obj);
			if (objs->empty())
			{
				objectTree.erase(obj->getName());
			}
		}
		obj->isRelease = true;
	}


	void CobjectManage::removeObject(char *name)
	{
		if (objectTree.find(name) != objectTree.end())
		{
			list<Cobject*>*objs = &objectTree[name];
			list<Cobject*>::iterator iter;
			for (iter = objs->begin(); iter != objs->end(); iter++)
			{
				(*iter)->isRelease = true;
			}
			objs->clear();
			objectTree.erase(name);
		}
	}

	Cobject* CobjectManage::findObject(char *name)
	{
		if (objectTree.find(name) == objectTree.end())
			return NULL;

		return *objectTree[name].begin();
	}

	list<Cobject*> *CobjectManage::findObjects(char *name)
	{
		if (objectTree.find(name) == objectTree.end())
			return NULL;

		return &objectTree[name];
	}


	CobjectManage::~CobjectManage(void)
	{
		map<string, list<Cobject*>>::iterator iter2;
		for (iter2 = objectTree.begin(); iter2 != objectTree.end(); iter2++)
		{
			list<Cobject*> *objs = &iter2->second;
			objs->clear();
		}
		objectTree.clear();

		for (auto iter = objectList.begin(); iter != objectList.end();)
		{
			if ((*iter)->getObjectType()==3)
			{iter++;	continue;}
			
			delete (*iter);
			objectList.erase(iter++);
		}
		objectList.clear();
	}

}
