#include "Engine.h"



Vector2 Matrix3::operator*(const Vector2 &v)
{
	return Vector2(v.x*m[0][0] + v.y*m[1][0] + m[3][0], v.x*m[0][1] + v.y*m[1][1] + m[3][1]);
}
 
Matrix3 Matrix3::operator*(Matrix3&mat)
{
	Matrix3 temp;
	for (int i = 0; i < 4; i++)
	{
		for (int j = 0; j < 4; j++)
		{
			temp.m[i][j] =
			m[i][0] * mat.m[0][j] +
			m[i][1] * mat.m[1][j] +
			m[i][2] * mat.m[2][j] +
			m[i][3] * mat.m[3][j];
		}
	}
	return temp;
}

Matrix3 &Matrix3::operator*=(const Matrix3 &mat)
{
	Matrix3 cal=*this;
	for (int i = 0; i < 4; i++)
		for (int j = 0; j < 4; j++)
			m[i][j] =
			cal.m[i][0] * mat.m[0][j] +
			cal.m[i][1] * mat.m[1][j] +
			cal.m[i][2] * mat.m[2][j] +
			cal.m[i][3] * mat.m[3][j];

	return *this;
}


Matrix3 &Matrix3::Rotate(float angle)			//绕Z轴旋转
{
	return ::Rotate(*this, angle);
}

Matrix3 &Matrix3::Translate(float x, float y,float z)			//平移
{
	return ::Translate(*this, x, y,z);
}
Matrix3 &Matrix3::Translate(float x, float y)
{
	return ::Translate(*this, x, y);
}

Matrix3 &Matrix3::Scale(float x, float y)			//比例
{
	return ::Scale(*this, x, y);
}

Matrix3 &Matrix3::FlipX()			//x轴翻转
{
	return ::FlipX(*this);
}

Matrix3 &Matrix3::FlipY()			//y轴翻转
{
	return ::FlipY(*this);
}

void Vec2TransformCoord(Vector2 &newVec, Vector2 &cornerPoint, Matrix3 &world_matrix)
{
	Vector2 temp;
	temp.x = cornerPoint.x*world_matrix.m[0][0]+ cornerPoint.y*world_matrix.m[0][1]+ world_matrix.m[3][0];
	temp.y= cornerPoint.x*world_matrix.m[1][0] + cornerPoint.y*world_matrix.m[1][1]+ world_matrix.m[3][1];
	newVec = temp;
}

Matrix3::~Matrix3()
{
}

//以上为类成员函数


//以下为全局函数


Matrix3 operator*(const Matrix3 &mat1, const Matrix3 &mat2)
{
	Matrix3 temp;
	for (int i = 0; i < 4; i++)
	{
		for (int j = 0; j < 4; j++)
		{
			temp.m[i][j] =
				mat1.m[i][0] * mat2.m[0][j] +
				mat1.m[i][1] * mat2.m[1][j] +
				mat1.m[i][2] * mat2.m[2][j] +
				mat1.m[i][3] * mat2.m[3][j];
		}
	}
	return temp;
}

Vector2 operator*(const Vector2 &v, const Matrix3 &mat)
{
	return Vector2(v.x*mat.m[0][0] + v.y*mat.m[1][0] + mat.m[3][0], v.x*mat.m[0][1] + v.y*mat.m[1][1] + mat.m[3][1]);
}

Matrix3 &Rotate(Matrix3 &mat, float angle)
{
	mat.m[0][0] = cos(GL_PI / 180 * angle); mat.m[0][1] = sin(GL_PI / 180 * angle);
	mat.m[1][0] = -1 * sin(GL_PI / 180 * angle); mat.m[1][1] = cos(GL_PI / 180 * angle);
	return mat;
}

Matrix3 &Translate(Matrix3 &mat, float x, float y,float z)
{
	mat.m[3][0] = x;
	mat.m[3][1] = y;
	mat.m[3][2] = z;
	return mat;
}


Matrix3 &Translate(Matrix3 &mat, float x, float y)
{
	mat.m[3][0] = x;
	mat.m[3][1] = y;
	return mat;
}

Matrix3 &Scale(Matrix3 &mat, float x, float y)
{
	mat.m[0][0] *= x;
	mat.m[1][1] *= y;
	return mat;
}

Matrix3 &FlipX(Matrix3 &mat)			//x轴翻转
{
	mat.m[1][1] *= -1;
	return mat;
}

Matrix3 &FlipY(Matrix3 &mat)			//y轴翻转
{
	mat.m[0][0] *= -1;
	return mat;
}


//************3D******************

Matrix3D Matrix3D::operator*(Matrix3D &mat)
{
	Matrix3D temp;
	for (int i = 0; i < 4; i++)
	{
		for (int j = 0; j < 4; j++)
		{
			temp.m[i][j] =
				m[i][0] * mat.m[0][j] +
				m[i][1] * mat.m[1][j] +
				m[i][2] * mat.m[2][j] +
				m[i][3] * mat.m[3][j];
		}
	}
	return temp;
}

Matrix3D &Matrix3D::operator*=(Matrix3D &mat)
{
	Matrix3D cal = *this;
	for (int i = 0; i < 4; i++)
		for (int j = 0; j < 4; j++)
			m[i][j] =
			cal.m[i][0] * mat.m[0][j] +
			cal.m[i][1] * mat.m[1][j] +
			cal.m[i][2] * mat.m[2][j] +
			cal.m[i][3] * mat.m[3][j];

	return *this;
}


Vector3D Matrix3D::operator*(Vector3D&v)
{
	Vector3D res;
	res.x = m[0][0]*v.x+m[1][0]*v.y+m[2][0]*v.z ;
	res.y = m[0][1]*v.x+m[1][1]*v.y+m[2][2]*v.z;
	res.z = m[0][2]*v.x+m[1][2]*v.y+m[2][3]*v.z;

	return res;
}
 

Vector3D operator*(Vector3D v1, Vector3D v2)
{
	Vector3D temp;

	temp.x=v1.x*=v2.x;
	temp.y=v1.y*=v2.y;
	temp.z=v1.z*=v2.z;

	return temp;
}

void Matrix3D::XRotate(float angle)
{
	m[1][1] =cos(GL_PI/180*angle) ; m[1][2] =sin(GL_PI/180*angle) ;
	m[2][1] =-sin(GL_PI/180*angle); m[2][2] =cos(GL_PI/180*angle) ;

}

void Matrix3D::YRotate(float angle)
{
	m[0][0] =cos(GL_PI/180*angle); m[0][2] =-sin(GL_PI/180*angle) ;
	m[2][0] = sin(GL_PI / 180 * angle); m[2][2] =cos(GL_PI/180*angle);
}

void Matrix3D::ZRotate(float angle)
{
	m[0][0] = cos(GL_PI / 180 * angle); m[0][1] = sin(GL_PI / 180 * angle);
	m[1][0] = -sin(GL_PI / 180 * angle);m[1][1] = cos(GL_PI / 180 * angle);
}

void Matrix3D::Translate(float x, float y, float z)
{
	m[3][0] = x;
	m[3][1] = y;
	m[3][2] = z;
}

void Matrix3D::Scale(float x, float y, float z)
{
	m[0][0] *= x;
	m[1][1] *= y;
	m[2][2] *= z;
}

void Matrix3D::FlipX()
{
	m[1][1] *=-1;
}

void Matrix3D::FlipY()
{
	m[0][0] *= -1;
}

void Matrix3D::FlipZ()
{
	m[3][3] *= -1;
}

Matrix3D Matrix3D::MatrixInverse(Matrix3D &m)
{
	float fTemp[12], fDet;
	Matrix3D mTrans = MatrixTranspose(m);
	
	fTemp[0] = mTrans.mat[10] * mTrans.mat[15];
	fTemp[1] = mTrans.mat[11] * mTrans.mat[14];
	fTemp[2] = mTrans.mat[9] * mTrans.mat[15];
	fTemp[3] = mTrans.mat[11] * mTrans.mat[13];
	fTemp[4] = mTrans.mat[9] * mTrans.mat[14];
	fTemp[5] = mTrans.mat[10] * mTrans.mat[13];
	fTemp[6] = mTrans.mat[8] * mTrans.mat[15];
	fTemp[7] = mTrans.mat[11] * mTrans.mat[12];
	fTemp[8] = mTrans.mat[8] * mTrans.mat[14];
	fTemp[9] = mTrans.mat[10] * mTrans.mat[12];
	fTemp[10] = mTrans.mat[8] * mTrans.mat[13];
	fTemp[11] = mTrans.mat[9] * mTrans.mat[12];

	Matrix3D res;
	res.mat[0] = fTemp[0] * mTrans.mat[5] + fTemp[3] * mTrans.mat[6] + fTemp[4] * mTrans.mat[7];
	res.mat[0] -= fTemp[1] * mTrans.mat[5] + fTemp[2] * mTrans.mat[6] + fTemp[5] * mTrans.mat[7];
	res.mat[1] = fTemp[1] * mTrans.mat[4] + fTemp[6] * mTrans.mat[6] + fTemp[9] * mTrans.mat[7];
	res.mat[1] -= fTemp[0] * mTrans.mat[4] + fTemp[7] * mTrans.mat[6] + fTemp[8] * mTrans.mat[7];
	res.mat[2] = fTemp[2] * mTrans.mat[4] + fTemp[7] * mTrans.mat[5] + fTemp[10] * mTrans.mat[7];
	res.mat[2] -= fTemp[3] * mTrans.mat[4] + fTemp[6] * mTrans.mat[5] + fTemp[11] * mTrans.mat[7];
	res.mat[3] = fTemp[5] * mTrans.mat[4] + fTemp[8] * mTrans.mat[5] + fTemp[11] * mTrans.mat[6];
	res.mat[3] -= fTemp[4] * mTrans.mat[4] + fTemp[9] * mTrans.mat[5] + fTemp[10] * mTrans.mat[6];
	res.mat[4] = fTemp[1] * mTrans.mat[1] + fTemp[2] * mTrans.mat[2] + fTemp[5] * mTrans.mat[3];
	res.mat[4] -= fTemp[0] * mTrans.mat[1] + fTemp[3] * mTrans.mat[2] + fTemp[4] * mTrans.mat[3];
	res.mat[5] = fTemp[0] * mTrans.mat[0] + fTemp[7] * mTrans.mat[2] + fTemp[8] * mTrans.mat[3];
	res.mat[5] -= fTemp[1] * mTrans.mat[0] + fTemp[6] * mTrans.mat[2] + fTemp[9] * mTrans.mat[3];
	res.mat[6] = fTemp[3] * mTrans.mat[0] + fTemp[6] * mTrans.mat[1] + fTemp[11] * mTrans.mat[3];
	res.mat[6] -= fTemp[2] * mTrans.mat[0] + fTemp[7] * mTrans.mat[1] + fTemp[10] * mTrans.mat[3];
	res.mat[7] = fTemp[4] * mTrans.mat[0] + fTemp[9] * mTrans.mat[1] + fTemp[10] * mTrans.mat[2];
	res.mat[7] -= fTemp[5] * mTrans.mat[0] + fTemp[8] * mTrans.mat[1] + fTemp[11] * mTrans.mat[2];


	fTemp[0] = mTrans.mat[2] * mTrans.mat[7];
	fTemp[1] = mTrans.mat[3] * mTrans.mat[6];
	fTemp[2] = mTrans.mat[1] * mTrans.mat[7];
	fTemp[3] = mTrans.mat[3] * mTrans.mat[5];
	fTemp[4] = mTrans.mat[1] * mTrans.mat[6];
	fTemp[5] = mTrans.mat[2] * mTrans.mat[5];
	fTemp[6] = mTrans.mat[0] * mTrans.mat[7];
	fTemp[7] = mTrans.mat[3] * mTrans.mat[4];
	fTemp[8] = mTrans.mat[0] * mTrans.mat[6];
	fTemp[9] = mTrans.mat[2] * mTrans.mat[4];
	fTemp[10] = mTrans.mat[0] * mTrans.mat[5];
	fTemp[11] = mTrans.mat[1] * mTrans.mat[4];


	res.mat[8] = fTemp[0] * mTrans.mat[13] + fTemp[3] * mTrans.mat[14] + fTemp[4] * mTrans.mat[15];
	res.mat[8] -= fTemp[1] * mTrans.mat[13] + fTemp[2] * mTrans.mat[14] + fTemp[5] * mTrans.mat[15];
	res.mat[9] = fTemp[1] * mTrans.mat[12] + fTemp[6] * mTrans.mat[14] + fTemp[9] * mTrans.mat[15];
	res.mat[9] -= fTemp[0] * mTrans.mat[12] + fTemp[7] * mTrans.mat[14] + fTemp[8] * mTrans.mat[15];
	res.mat[10] = fTemp[2] * mTrans.mat[12] + fTemp[7] * mTrans.mat[13] + fTemp[10] * mTrans.mat[15];
	res.mat[10] -= fTemp[3] * mTrans.mat[12] + fTemp[6] * mTrans.mat[13] + fTemp[11] * mTrans.mat[15];
	res.mat[11] = fTemp[5] * mTrans.mat[12] + fTemp[8] * mTrans.mat[13] + fTemp[11] * mTrans.mat[14];
	res.mat[11] -= fTemp[4] * mTrans.mat[12] + fTemp[9] * mTrans.mat[13] + fTemp[10] * mTrans.mat[14];
	res.mat[12] = fTemp[2] * mTrans.mat[10] + fTemp[5] * mTrans.mat[11] + fTemp[1] * mTrans.mat[9];
	res.mat[12] -= fTemp[4] * mTrans.mat[11] + fTemp[0] * mTrans.mat[9] + fTemp[3] * mTrans.mat[10];
	res.mat[13] = fTemp[8] * mTrans.mat[11] + fTemp[0] * mTrans.mat[8] + fTemp[7] * mTrans.mat[10];
	res.mat[13] -= fTemp[6] * mTrans.mat[10] + fTemp[9] * mTrans.mat[11] + fTemp[1] * mTrans.mat[8];
	res.mat[14] = fTemp[6] * mTrans.mat[9] + fTemp[11] * mTrans.mat[11] + fTemp[3] * mTrans.mat[8];
	res.mat[14] -= fTemp[10] * mTrans.mat[11] + fTemp[2] * mTrans.mat[8] + fTemp[7] * mTrans.mat[9];
	res.mat[15] = fTemp[10] * mTrans.mat[10] + fTemp[4] * mTrans.mat[8] + fTemp[9] * mTrans.mat[9];
	res.mat[15] -= fTemp[8] * mTrans.mat[9] + fTemp[11] * mTrans.mat[10] + fTemp[5] * mTrans.mat[8];

	fDet = mTrans.mat[0] * res.mat[0] +
		mTrans.mat[1] * res.mat[1] +
		mTrans.mat[2] * res.mat[2] +
		mTrans.mat[3] * res.mat[3];

	fDet = 1 / fDet;

	res.mat[0] *= fDet;
	res.mat[1] *= fDet;
	res.mat[2] *= fDet;
	res.mat[3] *= fDet;

	res.mat[4] *= fDet;
	res.mat[5] *= fDet;
	res.mat[6] *= fDet;
	res.mat[7] *= fDet;

	res.mat[8] *= fDet;
	res.mat[9] *= fDet;
	res.mat[10] *= fDet;
	res.mat[11] *= fDet;

	res.mat[12] *= fDet;
	res.mat[13] *= fDet;
	res.mat[14] *= fDet;
	res.mat[15] *= fDet;

	return res;
}



Vector3D Vec3TransformCoord(Matrix3D &m, Vector3D &v)
{
	Vector3D res;
	res.x = m.m[0][0] * v.x + m.m[1][0] * v.y + m.m[2][0] * v.z+m.m[3][0];
	res.y = m.m[0][1] * v.x + m.m[1][1] * v.y + m.m[2][1] * v.z+m.m[3][1];
	res.z = m.m[0][2] * v.x + m.m[1][2] * v.y + m.m[2][2] * v.z+m.m[3][2];
	return res;
}

Vector2 Vec3TransformCoord(Matrix3D &worldMat, Vector2 &v)
{
	Vector2 temp;
	temp.x = v.x*worldMat.m[0][0] + v.y*worldMat.m[1][0] + worldMat.m[3][0];
	temp.y = v.x*worldMat.m[0][1] + v.y*worldMat.m[1][1] + worldMat.m[3][1];
	return temp;
}

Vector3D Vec3TransformNormal(Matrix3D &m, Vector3D &v)
{
	Vector3D res;
	res.x = m.m[0][0] * v.x + m.m[1][0] * v.y + m.m[2][0] * v.z;
	res.y = m.m[0][1] * v.x + m.m[1][1] * v.y + m.m[2][1] * v.z;
	res.z = m.m[0][2] * v.x + m.m[1][2] * v.y + m.m[2][2] * v.z;
	return res;
}




Matrix3D MatrixRotationAxis(Vector3D &axis, float angle)
{
	float s = sin(angle*PI / 180);
	float c = cos(angle*PI / 180);
	Vector3D v = axis.Normalize(); 
	Vector3D a = v*(1.0f - c);
	Matrix3D res;
	res.m[0][0] = a.x*v.x + c;		res.m[0][1] = a.y*v.x - v.z*s;	res.m[0][2] = a.z*v.x + v.y*s;	res.m[0][3] = 0;
	res.m[1][0] = a.x*v.y + v.z*s;	res.m[1][1] = a.y*v.y + c;		res.m[1][2] = a.z*v.y - v.x*s;	res.m[1][3] = 0.0f;
	res.m[2][0] = a.x*v.z - v.y*s;	res.m[2][1] = a.y*v.z + v.x*s;	res.m[2][2] = a.z*v.z + c;		res.m[2][3] = 0;
	res.m[3][0] = 0;				res.m[3][1] = 0;				res.m[3][2] = 0;				res.m[3][3] = 1;

	return res;
}


Matrix3D MatrixRotationAxisRad(Vector3D &axis, float radian)
{
	float s = sin(radian);
	float c = cos(radian);
	Vector3D v = axis.Normalize();
	Vector3D a = v*(1.0f - c);
	Matrix3D res;
	res.m[0][0] = a.x*v.x + c;		res.m[0][1] = a.y*v.x - v.z*s;	res.m[0][2] = a.z*v.x + v.y*s;	res.m[0][3] = 0;
	res.m[1][0] = a.x*v.y + v.z*s;	res.m[1][1] = a.y*v.y + c;		res.m[1][2] = a.z*v.y - v.x*s;	res.m[1][3] = 0.0f;
	res.m[2][0] = a.x*v.z - v.y*s;	res.m[2][1] = a.y*v.z + v.x*s;	res.m[2][2] = a.z*v.z + c;		res.m[2][3] = 0;
	res.m[3][0] = 0;				res.m[3][1] = 0;				res.m[3][2] = 0;				res.m[3][3] = 1;

	return res;
}

Matrix3D YRotate(float angle)
{
	Matrix3D mat;
	mat.m[0][0] = cos(GL_PI / 180 * angle); mat.m[0][2] = sin(GL_PI / 180 * angle);
	mat.m[2][0] = -sin(GL_PI / 180 * angle); mat.m[2][2] = cos(GL_PI / 180 * angle);
	return mat;
}



Matrix3D MatrixTranspose(Matrix3D &m)
{
	Matrix3D res;

	res.mat[0] = m.mat[0]; res.mat[1] = m.mat[4]; res.mat[2] = m.mat[8];   res.mat[3] = m.mat[12];
	res.mat[4] = m.mat[1]; res.mat[5] = m.mat[5]; res.mat[6] = m.mat[9];   res.mat[7] = m.mat[13];
	res.mat[8] = m.mat[2]; res.mat[9] = m.mat[6]; res.mat[10] = m.mat[10]; res.mat[11] = m.mat[14];
	res.mat[12] = m.mat[3]; res.mat[13] = m.mat[7]; res.mat[14] = m.mat[11]; res.mat[15] = m.mat[15];

	return res;
}

Matrix3D MatrixInverse(Matrix3D &m)
{
	float fTemp[12], fDet;
	Matrix3D mTrans = MatrixTranspose(m);

	fTemp[0] = mTrans.mat[10] * mTrans.mat[15];
	fTemp[1] = mTrans.mat[11] * mTrans.mat[14];
	fTemp[2] = mTrans.mat[9] * mTrans.mat[15];
	fTemp[3] = mTrans.mat[11] * mTrans.mat[13];
	fTemp[4] = mTrans.mat[9] * mTrans.mat[14];
	fTemp[5] = mTrans.mat[10] * mTrans.mat[13];
	fTemp[6] = mTrans.mat[8] * mTrans.mat[15];
	fTemp[7] = mTrans.mat[11] * mTrans.mat[12];
	fTemp[8] = mTrans.mat[8] * mTrans.mat[14];
	fTemp[9] = mTrans.mat[10] * mTrans.mat[12];
	fTemp[10] = mTrans.mat[8] * mTrans.mat[13];
	fTemp[11] = mTrans.mat[9] * mTrans.mat[12];

	Matrix3D res;
	res.mat[0] = fTemp[0] * mTrans.mat[5] + fTemp[3] * mTrans.mat[6] + fTemp[4] * mTrans.mat[7];
	res.mat[0] -= fTemp[1] * mTrans.mat[5] + fTemp[2] * mTrans.mat[6] + fTemp[5] * mTrans.mat[7];
	res.mat[1] = fTemp[1] * mTrans.mat[4] + fTemp[6] * mTrans.mat[6] + fTemp[9] * mTrans.mat[7];
	res.mat[1] -= fTemp[0] * mTrans.mat[4] + fTemp[7] * mTrans.mat[6] + fTemp[8] * mTrans.mat[7];
	res.mat[2] = fTemp[2] * mTrans.mat[4] + fTemp[7] * mTrans.mat[5] + fTemp[10] * mTrans.mat[7];
	res.mat[2] -= fTemp[3] * mTrans.mat[4] + fTemp[6] * mTrans.mat[5] + fTemp[11] * mTrans.mat[7];
	res.mat[3] = fTemp[5] * mTrans.mat[4] + fTemp[8] * mTrans.mat[5] + fTemp[11] * mTrans.mat[6];
	res.mat[3] -= fTemp[4] * mTrans.mat[4] + fTemp[9] * mTrans.mat[5] + fTemp[10] * mTrans.mat[6];
	res.mat[4] = fTemp[1] * mTrans.mat[1] + fTemp[2] * mTrans.mat[2] + fTemp[5] * mTrans.mat[3];
	res.mat[4] -= fTemp[0] * mTrans.mat[1] + fTemp[3] * mTrans.mat[2] + fTemp[4] * mTrans.mat[3];
	res.mat[5] = fTemp[0] * mTrans.mat[0] + fTemp[7] * mTrans.mat[2] + fTemp[8] * mTrans.mat[3];
	res.mat[5] -= fTemp[1] * mTrans.mat[0] + fTemp[6] * mTrans.mat[2] + fTemp[9] * mTrans.mat[3];
	res.mat[6] = fTemp[3] * mTrans.mat[0] + fTemp[6] * mTrans.mat[1] + fTemp[11] * mTrans.mat[3];
	res.mat[6] -= fTemp[2] * mTrans.mat[0] + fTemp[7] * mTrans.mat[1] + fTemp[10] * mTrans.mat[3];
	res.mat[7] = fTemp[4] * mTrans.mat[0] + fTemp[9] * mTrans.mat[1] + fTemp[10] * mTrans.mat[2];
	res.mat[7] -= fTemp[5] * mTrans.mat[0] + fTemp[8] * mTrans.mat[1] + fTemp[11] * mTrans.mat[2];


	fTemp[0] = mTrans.mat[2] * mTrans.mat[7];
	fTemp[1] = mTrans.mat[3] * mTrans.mat[6];
	fTemp[2] = mTrans.mat[1] * mTrans.mat[7];
	fTemp[3] = mTrans.mat[3] * mTrans.mat[5];
	fTemp[4] = mTrans.mat[1] * mTrans.mat[6];
	fTemp[5] = mTrans.mat[2] * mTrans.mat[5];
	fTemp[6] = mTrans.mat[0] * mTrans.mat[7];
	fTemp[7] = mTrans.mat[3] * mTrans.mat[4];
	fTemp[8] = mTrans.mat[0] * mTrans.mat[6];
	fTemp[9] = mTrans.mat[2] * mTrans.mat[4];
	fTemp[10] = mTrans.mat[0] * mTrans.mat[5];
	fTemp[11] = mTrans.mat[1] * mTrans.mat[4];


	res.mat[8] = fTemp[0] * mTrans.mat[13] + fTemp[3] * mTrans.mat[14] + fTemp[4] * mTrans.mat[15];
	res.mat[8] -= fTemp[1] * mTrans.mat[13] + fTemp[2] * mTrans.mat[14] + fTemp[5] * mTrans.mat[15];
	res.mat[9] = fTemp[1] * mTrans.mat[12] + fTemp[6] * mTrans.mat[14] + fTemp[9] * mTrans.mat[15];
	res.mat[9] -= fTemp[0] * mTrans.mat[12] + fTemp[7] * mTrans.mat[14] + fTemp[8] * mTrans.mat[15];
	res.mat[10] = fTemp[2] * mTrans.mat[12] + fTemp[7] * mTrans.mat[13] + fTemp[10] * mTrans.mat[15];
	res.mat[10] -= fTemp[3] * mTrans.mat[12] + fTemp[6] * mTrans.mat[13] + fTemp[11] * mTrans.mat[15];
	res.mat[11] = fTemp[5] * mTrans.mat[12] + fTemp[8] * mTrans.mat[13] + fTemp[11] * mTrans.mat[14];
	res.mat[11] -= fTemp[4] * mTrans.mat[12] + fTemp[9] * mTrans.mat[13] + fTemp[10] * mTrans.mat[14];
	res.mat[12] = fTemp[2] * mTrans.mat[10] + fTemp[5] * mTrans.mat[11] + fTemp[1] * mTrans.mat[9];
	res.mat[12] -= fTemp[4] * mTrans.mat[11] + fTemp[0] * mTrans.mat[9] + fTemp[3] * mTrans.mat[10];
	res.mat[13] = fTemp[8] * mTrans.mat[11] + fTemp[0] * mTrans.mat[8] + fTemp[7] * mTrans.mat[10];
	res.mat[13] -= fTemp[6] * mTrans.mat[10] + fTemp[9] * mTrans.mat[11] + fTemp[1] * mTrans.mat[8];
	res.mat[14] = fTemp[6] * mTrans.mat[9] + fTemp[11] * mTrans.mat[11] + fTemp[3] * mTrans.mat[8];
	res.mat[14] -= fTemp[10] * mTrans.mat[11] + fTemp[2] * mTrans.mat[8] + fTemp[7] * mTrans.mat[9];
	res.mat[15] = fTemp[10] * mTrans.mat[10] + fTemp[4] * mTrans.mat[8] + fTemp[9] * mTrans.mat[9];
	res.mat[15] -= fTemp[8] * mTrans.mat[9] + fTemp[11] * mTrans.mat[10] + fTemp[5] * mTrans.mat[8];

	fDet = mTrans.mat[0] * res.mat[0] +
		mTrans.mat[1] * res.mat[1] +
		mTrans.mat[2] * res.mat[2] +
		mTrans.mat[3] * res.mat[3];

	fDet = 1 / fDet;

	res.mat[0] *= fDet;
	res.mat[1] *= fDet;
	res.mat[2] *= fDet;
	res.mat[3] *= fDet;

	res.mat[4] *= fDet;
	res.mat[5] *= fDet;
	res.mat[6] *= fDet;
	res.mat[7] *= fDet;

	res.mat[8] *= fDet;
	res.mat[9] *= fDet;
	res.mat[10] *= fDet;
	res.mat[11] *= fDet;

	res.mat[12] *= fDet;
	res.mat[13] *= fDet;
	res.mat[14] *= fDet;
	res.mat[15] *= fDet;

	return res;
}

Matrix3D FromToRotation(Vector3D from, Vector3D to)
{
	from.Normalize();
	to.Normalize();

	float angle = acos(from.dot(to));
	if (angle == 0)
	{
		return Matrix3D();
	}
	Vector3D axis = from.cross(to);
	axis.Normalize();

	return MatrixRotationAxisRad(axis, angle);
}

Matrix3D &MatrixRotationYawPitchRoll(float Yaw, float Pitch, float Roll)
{
	Matrix3D res;
	float sx = sin(Pitch); float sy = sin(Yaw); float sz = sin(Roll);
	float cx = cos(Pitch); float cy = cos(Yaw); float cz = cos(Roll);
	res.mat[0] = cz * cy - sx * sy * sz; res.mat[1] = cy * sz + sx * sy * cz; res.mat[2] = -sy * cx; res.mat[3] = 0.0f;
	res.mat[4] = -cx * sz;				res.mat[5] = cx * cz;				res.mat[6] = sx;	  res.mat[7] = 0.0f;
	res.mat[8] = sy * cz + sx * cy * sz; res.mat[9] = sy * sz - sx * cy * cz; res.mat[10] = cx * cy; res.mat[11] = 0.0f;
	res.mat[12] = 0.0f;					res.mat[13] = 0.0f;					res.mat[14] = 0.0f;	  res.mat[15] = 1.0f;
	return res;
}

Matrix3D &MatrixRotationY(float angle)
{
	float s = sin(angle);
	float c = cos(angle);

	Matrix3D res;
	res.mat[0] = c; res.mat[1] = 0; res.mat[2] = -s; res.mat[3] = 0.0f;
	res.mat[4] = 0; res.mat[5] = 1; res.mat[6] = 0; res.mat[7] = 0.0f;
	res.mat[8] = s; res.mat[9] = 0; res.mat[10] = c; res.mat[11] = 0.0f;
	res.mat[12] = 0.0f; res.mat[13] = 0.0f; res.mat[14] = 0.0f; res.mat[15] = 1.0f;

	return res;
}