//----------------------------------------------------
//--- GAMEGURU - M-LUA-General
//----------------------------------------------------

// Includes
#include "stdafx.h"
#include "gameguru.h"

// Globals
float g_fLastKnownFOVin = -1;

// Externals
extern UINT g_StereoEyeToggle;

#include "..\..\GameGuru\Imgui\imgui.h"
#ifndef IMGUI_DEFINE_MATH_OPERATORS
#define IMGUI_DEFINE_MATH_OPERATORS
#endif
#include "..\..\GameGuru\Imgui\imgui_internal.h"
#include "..\..\GameGuru\Imgui\imgui_impl_win32.h"
#include "..\..\GameGuru\Imgui\imgui_gg_dx11.h"
extern StoryboardStruct Storyboard;

#include ".\\..\..\\Guru-WickedMAX\\GPUParticles.h"
using namespace GPUParticles;
#include "GGTerrain\GGTerrain.h"
#include "GGTerrain\GGTrees.h"
using namespace GGTerrain;
using namespace GGTrees;

// 
//  LUA General Commands
// 

extern int g_iActivelyUsingVRNow;
void lua_correct_for_VR (void)
{
	if (g_iActivelyUsingVRNow != 0)
	{
		if (strnicmp(t.s_s.Get(), "press e ", 8) == NULL)
		{
			cstr pNewPromptText = cstr("Press Trigger ") + cstr(t.s_s.Get() + 8);
			t.s_s = pNewPromptText;
		}
		if (strnicmp(t.s_s.Get(), "e to ", 5) == NULL)
		{
			cstr pNewPromptText = cstr("Trigger to ") + cstr(t.s_s.Get() + 5);
			t.s_s = pNewPromptText;
		}
	}
}

void lua_prompt ( void )
{
	// changes press E for press trigger
	lua_correct_for_VR();

	char *tmp = t.s_s.Get();
	if (tmp[0] == 'Y' && tmp[11] == 'l') //Quickest way to compare.
	{
		if (strlen(Storyboard.gamename) > 0 && strlen(Storyboard.game_world_edge_text) > 0)
		{
			if (t.s_s == "You cannot leave the area of play")
			{
				t.s_s = Storyboard.game_world_edge_text;
			}
		}
	}
	if ( g_iActivelyUsingVRNow != 0 )
	{
		// use VR prompt instead
		lua_prompt3d ( t.s_s.Get(), Timer(), 0 );
	}
	else
	{
		t.luaglobal.scriptprompttime=Timer();
		t.luaglobal.scriptprompt_s=t.s_s;
	}
}

void lua_promptimage ( void )
{
	if ( g.vrqcontrolmode != 0 )
	{
		// use VR prompt instead
		char imgname[MAX_PATH];
		sprintf(imgname, "image%d", t.v); //PE: Need this so we are able to go from one image zone to another.
		lua_prompt3d (imgname, Timer(), t.v );
	}
}

void lua_promptduration ( void )
{
	// changes press E for press trigger
	lua_correct_for_VR();

	extern int g_iActivelyUsingVRNow;
	if ( g_iActivelyUsingVRNow != 0 )
	{
		// use VR prompt instead
		lua_prompt3d ( t.s_s.Get(), Timer()+t.v, 0 );
	}
	else
	{
		t.luaglobal.scriptprompttime=Timer()+t.v;
		t.luaglobal.scriptprompt_s=t.s_s;
	}
}

void lua_prompttextsize ( void )
{
	t.luaglobal.scriptprompttextsize=t.v;
}

void lua_promptlocalcore ( int iTrueLocalOrForVR , int addtime = 1000)
{
	if (t.e < 0 || t.e >= t.entityelement.size())
		return;

	// changes press E for press trigger
	lua_correct_for_VR();

	extern int g_iActivelyUsingVRNow;
	if ( g_iActivelyUsingVRNow != 0 )
	{
		// use VR prompt instead
		if ( iTrueLocalOrForVR == 0 ) lua_prompt3d ( t.s_s.Get(), Timer()+ addtime, 0 );
		float fObjCtrX = GetObjectCollisionCenterX(t.entityelement[t.e].obj);
		float fObjCtrZ = GetObjectCollisionCenterZ(t.entityelement[t.e].obj);
		float fObjHeight = ObjectSizeY(t.entityelement[t.e].obj);
		float fObjAngle = ObjectAngleY(t.entityelement[t.e].obj);
		int iEntID = t.entityelement[t.e].bankindex;
		if (t.entityprofile[iEntID].ischaracter != 0)
		{
			// characters facing other way, so align local prompt so can read right way
			fObjAngle += 180.0f;
		}
		bool bAngleToFaceCameraExactly = false;
		bool bUseCharacterPositioning = false;
		if ( iTrueLocalOrForVR > 0 )
		{
			// if PromptLocalForVR mode 1 used, always face player
			float fDX = t.entityelement[t.e].x - CameraPositionX(0);
			float fDZ = t.entityelement[t.e].z - CameraPositionZ(0);
			float fDA = atan2deg ( fDX, fDZ );
			fObjAngle = fDA;

			// if PromptLocalForVR mode 2 used, also elevate text toi above entity (for characters)
			if ( iTrueLocalOrForVR == 2 ) bUseCharacterPositioning = true;

			// if PromptLocalForVR mode 3, object may be on floor so need to angle upwards too
			if ( iTrueLocalOrForVR == 3 ) bAngleToFaceCameraExactly = true;
		}
		// factor in characters as want text over the head
		float fHeightAdjustment = (fObjHeight/2.0f);
		if ( t.entityprofile[t.entityelement[t.e].bankindex].ischaracter > 0 ) bUseCharacterPositioning = true;
		if ( bUseCharacterPositioning == true ) fHeightAdjustment = fObjHeight * 1.2f;
		if ( iTrueLocalOrForVR == 0 ) 
			lua_positionprompt3d ( 0, t.entityelement[t.e].x+fObjCtrX, t.entityelement[t.e].y+fHeightAdjustment, t.entityelement[t.e].z+fObjCtrZ, fObjAngle, bAngleToFaceCameraExactly );
		else
			lua_positionprompt3d ( t.e, t.entityelement[t.e].x+fObjCtrX, t.entityelement[t.e].y+fHeightAdjustment, t.entityelement[t.e].z+fObjCtrZ, fObjAngle, bAngleToFaceCameraExactly );
	}
	else
	{
		if ( iTrueLocalOrForVR == 1 )
		{
			t.luaglobal.scriptprompttime=Timer()+t.v;
			t.luaglobal.scriptprompt_s=t.s_s;
		}
		else
		{
			t.entityelement[t.e].overpromptuse3D = false;
			t.entityelement[t.e].overprompt_s=t.s_s;
			t.entityelement[t.e].overprompttimer=Timer()+ addtime;
			extern bool bActivatePromptXYOffset;
			extern int iPromptXOffset;
			extern int iPromptYOffset;
			bActivatePromptXYOffset = false;
			iPromptXOffset = 0;
			iPromptYOffset = 0;
		}
	}
}

void lua_promptlocal ( void )
{
	lua_promptlocalcore ( 0 );
}

void lua_promptlocalforvrmode ( void )
{
	t.promptlocalforvrmode = t.v_f;
}

void lua_promptlocalforvr ( void )
{
	lua_promptlocalcore ( t.promptlocalforvrmode );
}

void lua_text ( void )
{
	if (  t.tluarealcoords  ==  0 ) 
	{
		if (  t.luaText.x  ==  -1 ) 
		{
			t.luaText.x = (GetDisplayWidth()-getbitmapfontwidth(t.luaText.txt.Get(),t.luaText.size))/2;
		}
		else
		{
			if (  t.tluaTextCenterX  ==  0 ) 
			{
				t.luaText.x = (t.luaText.x * GetDisplayWidth()) / 100.0;
			}
			else
			{
				t.luaText.x = ((t.luaText.x * GetDisplayWidth()) / 100.0) - (getbitmapfontwidth(t.luaText.txt.Get(),t.luaText.size)/2);
			}
		}
		t.tluaTextCenterX = 0;
		t.luaText.y = (t.luaText.y * GetDisplayHeight()) / 100.0;
		if (  t.luaText.size  ==  1  )  t.luaText.y  =  t.luaText.y - 18;
		if (  t.luaText.size  ==  2  )  t.luaText.y  =  t.luaText.y - 10;
		if (  t.luaText.size  ==  3  )  t.luaText.y  =  t.luaText.y - 21;
	}
	t.tluarealcoords = 0;

	if (  t.steamDoDropShadow  ==  1 ) 
	{
		t.steamDoDropShadow = 0;
		pastebitmapfontcolor(t.luaText.txt.Get(),t.luaText.x+2,t.luaText.y+2,t.luaText.size,255,0,0,0);
	}
	if (  g.mp.steamDoColorText  ==  1 ) 
	{
		g.mp.steamDoColorText = 0;
		pastebitmapfontcolor(t.luaText.txt.Get(),t.luaText.x,t.luaText.y,t.luaText.size,t.tluatextalpha,g.mp.steamColorRed,g.mp.steamColorGreen,g.mp.steamColorBlue);
	}
	else
	{
		pastebitmapfont(t.luaText.txt.Get(),t.luaText.x,t.luaText.y,t.luaText.size,255);
	}
	t.tluatextalpha = 255;
}

///

void lua_prompt3d ( LPSTR pTextToRender, DWORD dwPrompt3DTime, int iImageIndex )
{
	// set prompt 3D - only regenerate if text changes
	t.luaglobal.scriptprompt3dtime = dwPrompt3DTime;
	if ( strcmp ( pTextToRender, t.luaglobal.scriptprompt3dtext ) != NULL )
	{
		strcpy ( t.luaglobal.scriptprompt3dtext, pTextToRender );
		t.luaglobal.scriptprompt3dX = 0.0f;
		t.luaglobal.scriptprompt3dY = 0.0f;
		t.luaglobal.scriptprompt3dZ = 0.0f;
		t.luaglobal.scriptprompt3dAY = 0.0f;
		t.luaglobal.scriptprompt3dFaceCamera = false;
		t.luaglobal.scriptprompttype = 1;
		if ( iImageIndex > 0 ) 
			t.luaglobal.scriptprompttype = 2;

		// create 3d object for text or image
		if ( ObjectExist(g.prompt3dobjectoffset)==1 ) DeleteObject ( g.prompt3dobjectoffset );

		if ( ObjectExist(g.prompt3dobjectoffset)==0 )
		{
			WickedCall_PresetObjectRenderLayer(GGRENDERLAYERS_CURSOROBJECT);
			if (t.luaglobal.scriptprompttype == 1)
			{
				MakeObjectPlane(g.prompt3dobjectoffset, 512 / 5.0f, 32.0f / 5.0f, 0, true); //PE: We need a reverse plane for image to not be inverted.
			}
			else
			{
				//Make Ratio here.
				float fix = ImageWidth(iImageIndex);
				float fiy = ImageHeight(iImageIndex);
				float fxRatio = fix / fiy;
				float fyRatio = 1.0;
				float fPlaneSize = 50.0f;
				if (fix > fiy)
				{
					fxRatio = 1.0;
					fyRatio = fiy / fix;
					if(fPlaneSize*fyRatio < 40 && 70.0*fyRatio >= 50.0 ) fPlaneSize = 70.0f; //Allow it to grow to 70 width.
				}
				MakeObjectPlane(g.prompt3dobjectoffset, fPlaneSize*fxRatio, fPlaneSize*fyRatio, 0, true); //PE: We need a reverse plane for image to not be inverted.
			}
			WickedCall_PresetObjectRenderLayer(GGRENDERLAYERS_NORMAL);

			PositionObject ( g.prompt3dobjectoffset, -100000, -100000, -100000 );
			SetObjectEffect ( g.prompt3dobjectoffset, g.guishadereffectindex );
			DisableObjectZDepth ( g.prompt3dobjectoffset );
			DisableObjectZRead ( g.prompt3dobjectoffset );
			SetSphereRadius ( g.prompt3dobjectoffset, 0 );

			// normal or VR
			if ( g.vrglobals.GGVREnabled > 0 )
				SetObjectMask ( g.prompt3dobjectoffset, (1<<6) + (1<<7) + 1 );
			else
				SetObjectMask ( g.prompt3dobjectoffset, 1 );
		}

		WickedCall_PresetObjectTextureFromImagePtr(true,1);
		if (t.luaglobal.scriptprompttype == 2) //No emmisive in images.
			WickedCall_PresetObjectPutInEmissive(0);

		// text or image
		int iImageBeingUsed = 0;
		if ( t.luaglobal.scriptprompttype == 1 )
		{
			// render text to texture
			if ( BitmapExist(2) == 0 ) CreateBitmap ( 2, 1024, 1024 );
			SetCurrentBitmap ( 2 );
			CLS ( Rgb(64,64,64) );
			//Change font size , so we can read all the text.
			bool bExpandImage = false;
			if (strlen(pTextToRender) > 30)
				bExpandImage = true;

			int fontsize = 4;
			if (strlen(pTextToRender) > 200)
				fontsize = 1;
			else if (strlen(pTextToRender) > 120)
				fontsize = 2; //It is getting a bit to small , perhaps wrap text instead ?
			else if (strlen(pTextToRender) > 60)
				fontsize = 3;

			//Expand to 1024 to allow more text.
			{
				if (bExpandImage)
				{
					pastebitmapfontcenter(pTextToRender, 512, 0, fontsize, 255);
					GrabImage(g.prompt3dimageoffset, 0, 0, 1024, 64, 3);
				}
				else
				{
					pastebitmapfontcenter(pTextToRender, 256, 0, fontsize, 255);
					GrabImage(g.prompt3dimageoffset, 0, 0, 512, 64, 3);
				}
			}
			SetCurrentBitmap ( 0 );

			// apply to object
			TextureObject ( g.prompt3dobjectoffset, 0, g.prompt3dimageoffset );
			iImageBeingUsed = g.prompt3dimageoffset;
		}
		else
		{
			// render image instead of text
			TextureObject(g.prompt3dobjectoffset, iImageIndex);
			iImageBeingUsed = iImageIndex;
		}

		sObject* pBackObject = GetObjectData(g.prompt3dobjectoffset);
		if (pBackObject)
		{
			WickedCall_SetObjectCastShadows(pBackObject, false);

			for (int iMesh = 0; iMesh < pBackObject->iMeshCount; iMesh++)
			{
				sMesh* pMesh = pBackObject->ppMeshList[iMesh];
				if (pMesh)
				{
					//SHADERTYPE_UNLIT need higher diffuse values ?
					pMesh->mMaterial.Diffuse.r = 1.0f;
					pMesh->mMaterial.Diffuse.g = 1.0f;
					pMesh->mMaterial.Diffuse.b = 1.0f;
					pMesh->mMaterial.Diffuse.a = 1.0f;
					wiScene::MeshComponent* mesh = wiScene::GetScene().meshes.GetComponent(pMesh->wickedmeshindex);
					if (mesh)
					{
						uint64_t materialEntity = mesh->subsets[0].materialID;
						wiScene::MaterialComponent* pObjectMaterial = wiScene::GetScene().materials.GetComponent(materialEntity);
						if (pObjectMaterial)
						{
							pObjectMaterial->SetReflectance(0.0f);
							pObjectMaterial->shaderType = wiScene::MaterialComponent::SHADERTYPE_UNLIT; //PE: 1:1 mapping.
							//PE: Also ignoes all other material settings , so its perfect.
							pObjectMaterial->SetDirty(true);
						}
					}
					WickedCall_SetMeshMaterial(pMesh,true);
				}
			}
			WickedCall_SetObjectMetalness(pBackObject, 0.0f);
			WickedCall_SetObjectRoughness(pBackObject, 0.0f);
		}

		WickedCall_PresetObjectTextureFromImagePtr(false,0);
		SetObjectTransparency(g.prompt3dobjectoffset, 1);

		// after create new prompt, need it positioned and visible right away!
		lua_updateprompt3d();
	}
}

void lua_positionprompt3d ( int e, float fX, float fY, float fZ, float fAngleY, bool bFaceCameraExactly )
{
	if ( e == 0 )
	{
		t.luaglobal.scriptprompt3dX = fX;
		t.luaglobal.scriptprompt3dY = fY;
		t.luaglobal.scriptprompt3dZ = fZ;
		t.luaglobal.scriptprompt3dAY = fAngleY;
		t.luaglobal.scriptprompt3dFaceCamera = bFaceCameraExactly;
		lua_updateprompt3d();
	}
	else
	{
		t.entityelement[e].overpromptuse3D = true; 
		t.entityelement[e].overprompttimer = Timer()+100;
		t.entityelement[e].overprompt3dX = fX;
		t.entityelement[e].overprompt3dY = fY;
		t.entityelement[e].overprompt3dZ = fZ;
		t.entityelement[e].overprompt3dAY = fAngleY;
		t.entityelement[e].overprompt3dFaceCamera = bFaceCameraExactly; 
		lua_updateperentity3d ( e, t.s_s.Get(), fX, fY, fZ, fAngleY, bFaceCameraExactly );
	}
}

void lua_updateprompt3d ( void )
{
	// position 3d prompt and face camera
	float fX = t.luaglobal.scriptprompt3dX;
	float fY = t.luaglobal.scriptprompt3dY;
	float fZ = t.luaglobal.scriptprompt3dZ;
	float fA = t.luaglobal.scriptprompt3dAY;
	bool bFaceCamera = t.luaglobal.scriptprompt3dFaceCamera;
	if ( fX == 0.0f && fY == 0.0f && fZ == 0.0f )
	{
		// projects forward from camera pos, finds floor and raises up 50 units, should stay put in all render views
		float fStCamX = CameraPositionX();
		float fStCamY = CameraPositionY();
		float fStCamZ = CameraPositionZ();
		float fStCamAX = CameraAngleX();
		float fStCamAY = CameraAngleY();
		float fStCamAZ = CameraAngleZ();
		if ( g.vrglobals.GGVREnabled != 0 && g.vrglobals.GGVRUsingVRSystem == 1 )
		{
			RotateCamera ( 0, CameraAngleX(0), CameraAngleY(0), CameraAngleZ(0) );
			bFaceCamera = true;
		}
		else
		{
			RotateCamera ( 0, 0, CameraAngleY(0), 0 );
		}
		MoveCamera ( 0, 75.0f );
		fX = CameraPositionX(0);
		fZ = CameraPositionZ(0);
		fY = BT_GetGroundHeight(t.terrain.TerrainID,fX,fZ) + 50.0f;
		fA = CameraAngleY(0);
		PositionCamera ( 0,  fStCamX, fStCamY, fStCamZ );
		RotateCamera ( 0, fStCamAX, fStCamAY, fStCamAZ );
	}
	if ( ObjectExist( g.prompt3dobjectoffset ) == 1 )
	{
		PositionObject ( g.prompt3dobjectoffset, fX, fY, fZ );
		PointObject ( g.prompt3dobjectoffset, ObjectPositionX(t.aisystem.objectstartindex), ObjectPositionY(t.aisystem.objectstartindex)+35.0f, ObjectPositionZ(t.aisystem.objectstartindex) );
		MoveObject ( g.prompt3dobjectoffset, 15.0f );
		if ( bFaceCamera == true )
		{
			PointObject ( g.prompt3dobjectoffset, CameraPositionX(0), fY, CameraPositionZ(0) );
		}
		else
		{
			RotateObject ( g.prompt3dobjectoffset, 0, fA+180.0f, 0 );
		}
		ShowObject ( g.prompt3dobjectoffset );
	}
}

void lua_hideprompt3d ( void )
{
	if ( ObjectExist( g.prompt3dobjectoffset ) == 1 ) HideObject ( g.prompt3dobjectoffset );
	t.luaglobal.scriptprompt3dtime = 0;
}

void lua_freeprompt3d ( void )
{
	if ( ObjectExist( g.prompt3dobjectoffset ) == 1 )
	{
		DeleteObject ( g.prompt3dobjectoffset );
	}
}

void lua_updateperentity3d ( int e, LPSTR pText, float fX, float fY, float fZ, float fA, bool bFaceCamera )
{
	// object for text render
	int iPerEntity3dObjectID = g.perentitypromptoffset + e;

	// set prompt 3D - only regenerate if text changes
	if ( strcmp ( pText, t.entityelement[e].overprompt_s.Get() ) != NULL )
	{
		// new text to display
		t.entityelement[e].overprompt_s = pText;

		WickedCall_PresetObjectTextureFromImagePtr(true,1);

		// create 3d object for text or image
		if ( ObjectExist(iPerEntity3dObjectID)==1 ) DeleteObject ( iPerEntity3dObjectID );
		if ( ObjectExist(iPerEntity3dObjectID)==0 )
		{
			WickedCall_PresetObjectRenderLayer(GGRENDERLAYERS_CURSOROBJECT);
			MakeObjectPlane ( iPerEntity3dObjectID, 512/5.0f, 32.0f/5.0f );
			WickedCall_PresetObjectRenderLayer(GGRENDERLAYERS_NORMAL);
			PositionObject ( iPerEntity3dObjectID, -100000, -100000, -100000 );
			SetObjectEffect ( iPerEntity3dObjectID, g.guishadereffectindex );
			DisableObjectZDepth ( iPerEntity3dObjectID );
			DisableObjectZRead ( iPerEntity3dObjectID );
			SetSphereRadius ( iPerEntity3dObjectID, 0 );
			if ( g.vrglobals.GGVREnabled > 0 )
				SetObjectMask ( iPerEntity3dObjectID, (1<<6) + (1<<7) + 1 );
			else
				SetObjectMask ( iPerEntity3dObjectID, 1 );
		}

		// render text to texture
		//PE: We need a new bitmap here (3) so if your in a textzone you can also see entity prompts.
		if ( BitmapExist(3) == 0 ) CreateBitmap ( 3, 1024, 1024 );
		SetCurrentBitmap ( 3 );
		CLS ( Rgb(64,64,64) );
		pastebitmapfontcenter ( pText, 256, 0, 4, 255);
		int iPerEntityImageID = g.perentitypromptimageoffset + e;
		GrabImage ( iPerEntityImageID, 0, 0, 512, 64, 3 );
		SetCurrentBitmap ( 0 );

		// apply to object
		TextureObject ( iPerEntity3dObjectID, 0, iPerEntityImageID );
		WickedCall_PresetObjectTextureFromImagePtr(false,0);
		SetObjectTransparency(iPerEntity3dObjectID, 1); //PE: Transparent not really good before we can disable depth test in wicked.
	}

	// position 3d prompt and face camera
	if ( ObjectExist( iPerEntity3dObjectID ) == 1 )
	{
		PositionObject ( iPerEntity3dObjectID, fX, fY, fZ );
		PointObject ( iPerEntity3dObjectID, ObjectPositionX(t.aisystem.objectstartindex), ObjectPositionY(t.aisystem.objectstartindex)+35.0f, ObjectPositionZ(t.aisystem.objectstartindex) );
		MoveObject ( iPerEntity3dObjectID, 20.0f );
		if ( bFaceCamera == true )
			PointObject ( iPerEntity3dObjectID, CameraPositionX(0), CameraPositionY(0), CameraPositionZ(0) );
		else
			RotateObject ( iPerEntity3dObjectID, 0, fA+180.0f, 0 );
		ShowObject ( iPerEntity3dObjectID );
	}
}

void lua_hideperentity3d ( int e )
{
	int iPerEntity3dObjectID = g.perentitypromptoffset + e;
	if ( ObjectExist( iPerEntity3dObjectID ) == 1 ) HideObject ( iPerEntity3dObjectID );
	t.entityelement[e].overprompttimer = 0;
}

void lua_freeallperentity3d ( void )
{
	for ( int e = 0; e < g.entityelementmax; e++ )
	{
		int iPerEntity3dObjectID = g.perentitypromptoffset + e;
		if ( ObjectExist( iPerEntity3dObjectID ) == 1 ) DeleteObject ( iPerEntity3dObjectID );
		int iPerEntity3dIImageID = g.perentitypromptimageoffset + e;
		if ( ImageExist( iPerEntity3dIImageID ) == 1 ) DeleteImage ( iPerEntity3dIImageID );
		t.entityelement[e].overprompt_s = "";
		t.entityelement[e].overprompttimer = 0;
	}
}

///
void Wicked_Update_Fog(void*);
void lua_setfognearest ( void )
{
	t.visuals.FogNearest_f=t.v_f;
	visuals_justshaderupdate();
	Wicked_Update_Fog((void *)&t.visuals);
}

void lua_setfogdistance ( void )
{
	t.visuals.FogDistance_f=t.v_f;
	visuals_justshaderupdate ( );
	Wicked_Update_Fog((void *)&t.visuals);
}

void lua_setfogred ( void )
{
	t.visuals.FogR_f=t.v_f;
	visuals_justshaderupdate ( );
	Wicked_Update_Fog((void *)&t.visuals);
}

void lua_setfoggreen ( void )
{
	t.visuals.FogG_f=t.v_f;
	visuals_justshaderupdate ( );
	Wicked_Update_Fog((void *)&t.visuals);
}

void lua_setfogblue ( void )
{
	t.visuals.FogB_f=t.v_f;
	visuals_justshaderupdate ( );
	Wicked_Update_Fog((void *)&t.visuals);
}

void lua_setfogintensity ( void )
{
	//PE: In wicked this is height.
	visuals_justshaderupdate ( );
	t.visuals.FogA_f = t.v_f;
	Wicked_Update_Fog((void *)&t.visuals);
}

void Wicked_Update_LightColors(void*);
void lua_setambienceintensity ( void )
{
	t.visuals.AmbienceIntensity_f=t.v_f;
	visuals_justshaderupdate ( );
	Wicked_Update_LightColors((void*)&t.visuals);
}

void lua_setambiencered ( void )
{
	t.visuals.AmbienceRed_f=t.v_f;
	visuals_justshaderupdate ( );
	Wicked_Update_LightColors((void*)&t.visuals);
}

void lua_setambiencegreen ( void )
{
	t.visuals.AmbienceGreen_f=t.v_f;
	visuals_justshaderupdate ( );
	Wicked_Update_LightColors((void*)&t.visuals);
}

void lua_setambienceblue ( void )
{
	t.visuals.AmbienceBlue_f=t.v_f;
	visuals_justshaderupdate ( );
	Wicked_Update_LightColors((void*)&t.visuals);
}

void lua_setsurfaceintensity ( void )
{
	t.visuals.SurfaceIntensity_f=t.v_f;
	visuals_justshaderupdate ( );
}

void lua_setsurfacered ( void )
{
	t.visuals.SurfaceRed_f=t.v_f;
	visuals_justshaderupdate ( );
}

void lua_setsurfacegreen ( void )
{
	t.visuals.SurfaceGreen_f=t.v_f;
	visuals_justshaderupdate ( );
}

void lua_setsurfaceblue ( void )
{
	t.visuals.SurfaceBlue_f=t.v_f;
	visuals_justshaderupdate ( );
}

void lua_setsurfacesunfactor ( void )
{
	t.visuals.SurfaceSunFactor_f=t.v_f;
	visuals_justshaderupdate ( );
}

void lua_setglobalspecular ( void )
{
	t.visuals.Specular_f=t.v_f;
	visuals_justshaderupdate ( );
}

void lua_setbrightness ( void )
{
	t.visuals.PostBrightness_f=t.v_f;
	visuals_justshaderupdate ( );
}

void lua_setconstrast ( void )
{
	t.visuals.PostContrast_f=t.v_f;
	visuals_justshaderupdate ( );
}

void lua_setpostbloom ( void )
{
	t.visuals.bloommode=t.v_f;
	visuals_justshaderupdate ( );
}

//PE: fix for https://github.com/TheGameCreators/GameGuruRepo/issues/615
//PE: To make it work on current and new levels , it will work on range 0.0-1.0 and range 0-100.

void lua_setpostvignetteradius ( void )
{
	if (t.v_f > 1.0) {
		t.visuals.VignetteRadius_f = t.v_f / 100.0;
	}
	else {
		t.visuals.VignetteRadius_f = t.v_f;
	}

	if (t.visuals.VignetteRadius_f > 1.0)
		t.visuals.VignetteRadius_f = 1.0;
	if (t.visuals.VignetteRadius_f < 0.0)
		t.visuals.VignetteRadius_f = 0.0;

	visuals_justshaderupdate ( );
}

void lua_setpostvignetteintensity ( void )
{
	if (t.v_f > 1.0) {
		t.visuals.VignetteIntensity_f = t.v_f / 100.0;
	}
	else {
		t.visuals.VignetteIntensity_f = t.v_f;
	}

	if (t.visuals.VignetteIntensity_f > 1.0)
		t.visuals.VignetteIntensity_f = 1.0;
	if (t.visuals.VignetteIntensity_f < 0.0)
		t.visuals.VignetteIntensity_f = 0.0;

	visuals_justshaderupdate ( );
}

void lua_setpostmotiondistance ( void )
{
	t.visuals.MotionDistance_f=t.v_f;
	visuals_CheckSetGlobalDepthSkipSystem();
	visuals_justshaderupdate ( );
}

void lua_setpostmotionintensity ( void )
{
	t.visuals.MotionIntensity_f=t.v_f;
	visuals_CheckSetGlobalDepthSkipSystem();
	visuals_justshaderupdate ( );
}

void lua_setpostdepthoffielddistance ( void )
{
	t.visuals.DepthOfFieldDistance_f=t.v_f;
	visuals_CheckSetGlobalDepthSkipSystem();
	visuals_justshaderupdate ( );
}

void lua_setpostdepthoffieldintensity ( void )
{
	t.visuals.DepthOfFieldIntensity_f=t.v_f;
	visuals_CheckSetGlobalDepthSkipSystem();
	visuals_justshaderupdate ( );
}

void lua_setpostlightraylength ( void )
{
	t.visuals.LightrayLength_f=t.v_f;
	visuals_justshaderupdate ( );
}

void lua_setpostlightrayquality ( void )
{
	t.visuals.LightrayQuality_f=t.v_f;
	visuals_justshaderupdate ( );
}

void lua_setpostlightraydecay ( void )
{
	t.visuals.LightrayDecay_f=t.v_f;
	visuals_justshaderupdate ( );
}

void lua_setpostsaoradius ( void )
{
	t.visuals.SAORadius_f=t.v_f;
	visuals_justshaderupdate ( );
}

void lua_setpostsaointensity ( void )
{
	t.visuals.SAOIntensity_f=t.v_f;
	visuals_justshaderupdate ( );
}

void lua_setpostlensflareintensity ( void )
{
	t.visuals.LensFlare_f=t.v_f;
	visuals_justshaderupdate ( );
}

void lua_setoptionreflection ( void )
{
	t.visuals.reflectionmode=t.v_f;
	visuals_justshaderupdate ( );
}

void lua_setoptionshadows ( void )
{
	t.visuals.shadowmode=t.v_f;
	visuals_justshaderupdate ( );
}

void lua_setoptionlightrays ( void )
{
	t.visuals.lightraymode=t.v_f;
	visuals_justshaderupdate ( );
}

void lua_setoptionvegetation ( void )
{
	t.visuals.vegetationmode=t.v_f;
	t.visuals.refreshvegetation = 1;
	visuals_justshaderupdate ( );
}

void lua_setoptionocclusion ( void )
{
	t.visuals.occlusionvalue=t.v_f;
	visuals_justshaderupdate ( );
}

void lua_setcameradistance ( void )
{
	//PE: for lua script to trigger far plane changes.
	//PE: t.visuals.refreshmaincameras = 1 do not work for near/farplane changes in wicked.
	t.visuals.CameraFAR_f=t.v_f; //PE: Only to display it in tab tab.
	void WickedCall_SetCameraFarPlanes(float farplane);
	WickedCall_SetCameraFarPlanes(t.v_f);
}

void lua_setcamerafov ( void )
{
	t.visuals.CameraFOV_f=t.v_f;
	t.visuals.refreshmaincameras = 1;
}

void lua_setcamerazoompercentage ( void )
{
	t.visuals.CameraFOVZoomed_f=t.v_f;
	visuals_justshaderupdate ( );
}

void lua_setcameraweaponfov ( void )
{
	t.visuals.WeaponFOV_f=t.v_f;
	visuals_justshaderupdate ( );
}

void lua_setterrainlodnear ( void )
{
	t.visuals.TerrainLOD1_f=t.v_f;
	visuals_justshaderupdate ( );
}

void lua_setterrainlodmid ( void )
{
	t.visuals.TerrainLOD2_f=t.v_f;
	visuals_justshaderupdate ( );
}

void lua_setterrainlodfar ( void )
{
	t.visuals.TerrainLOD3_f=t.v_f;
	visuals_justshaderupdate ( );
}

void lua_setterrainsize ( void )
{
	t.visuals.TerrainSize_f=t.v_f;
	visuals_justshaderupdate ( );
}

void lua_setvegetationquantity ( void )
{
	t.visuals.VegQuantity_f=t.v_f;
	t.visuals.refreshvegetation = 1;
	visuals_justshaderupdate ( );
}

void lua_setvegetationwidth ( void )
{
	t.visuals.VegWidth_f=t.v_f;
	t.visuals.refreshvegetation = 1;
	visuals_justshaderupdate ( );
}

void lua_setvegetationheight ( void )
{
	t.visuals.VegHeight_f=t.v_f;
	t.visuals.refreshvegetation = 1;
	visuals_justshaderupdate ( );
}

///

void lua_jumptolevel ( void )
{
	t.tleveltojump_s="";
	if ( t.e > 0 && Len(t.entityelement[t.e].eleprof.ifused_s.Get())>1 )
	{
		t.tleveltojump_s=Lower(t.entityelement[t.e].eleprof.ifused_s.Get());
		//PE: Prefer ifused_s if set. and level exists, otherwise use storyboard.
		cstr test = g.mysystem.mapbank_s + t.tleveltojump_s;
		if(pestrcasestr(t.tleveltojump_s.Get(),"mapbank\\"))
			test = t.tleveltojump_s;
		if (cstr(Lower(Right(test.Get(), 4))) != ".fpm")
			test = test + ".fpm";
		if (FileExist(cstr(g.fpscrootdir_s + "\\Files\\" + test).Get()) == 1)
		{
			//PE: OK to use.
			strcpy(t.game.pAdvanceWarningOfLevelFilename, t.tleveltojump_s.Get());
		}
		int iResetStates = 0;
		LPSTR pStringIn = t.s_s.Get();
		if (t.e == 0 && Len(pStringIn) == 1)
		{
			if (stricmp(pStringIn, "1") == NULL)
			{
				iResetStates = 1;
			}
		}
		game_jump_to_level_from_lua (iResetStates);
	}
	else
	{
		if ( Len(t.s_s.Get())>1 ) 
		{
			t.tleveltojump_s=t.s_s;
			game_jump_to_level_from_lua ( 0 );
		}
	}
	if ( t.tleveltojump_s == "" ) 
	{
		game_finish_level_from_lua ( );
	}
}

void lua_finishlevel ( void )
{
	game_finish_level_from_lua ( );
}

void lua_hideterrain ( void )
{
	t.hardwareinfoglobals.noterrain=1;
	extern void Wicked_Update_Visibles(void* voidvisual);
	Wicked_Update_Visibles(&t.visuals);
}

void lua_showterrain ( void )
{
	t.hardwareinfoglobals.noterrain=0;
	extern void Wicked_Update_Visibles(void* voidvisual);
	Wicked_Update_Visibles(&t.visuals);
}

void lua_hidewater ( void )
{
	if (t.hardwareinfoglobals.nowater == 1)
		return;

	t.hardwareinfoglobals.nowater=1;
	if (  ObjectExist(t.terrain.objectstartindex+5) == 1  )  HideObject (  t.terrain.objectstartindex+5 );
	ODESetDynamicCharacterController (  t.aisystem.objectstartindex,-10000,0,0,0,0,0,0 );

	// Wicked Water
	t.visuals.bWaterEnable = 0;
	extern void Wicked_Update_Visuals(void* voidvisual);
	float oldgdefaultwaterheight = g.gdefaultwaterheight;
	g.gdefaultwaterheight = t.terrain.waterliney_f;
	Wicked_Update_Visuals((void*)&t.visuals);
	g.gdefaultwaterheight = oldgdefaultwaterheight;
}

void lua_showwater ( void )
{
	if (t.hardwareinfoglobals.nowater == 0)
		return;
	t.hardwareinfoglobals.nowater=0;
	if (  ObjectExist(t.terrain.objectstartindex+5) == 1  )  ShowObject (  t.terrain.objectstartindex+5 );
	extern float g_fWaterLineY;
	ODESetDynamicCharacterController (  t.aisystem.objectstartindex,g_fWaterLineY,0,0,0,0,0,0 );

	// Wicked Water
	extern void Wicked_Update_Visuals(void* voidvisual);
	t.visuals.bWaterEnable = 1;
	float oldgdefaultwaterheight = g.gdefaultwaterheight;
	g.gdefaultwaterheight = t.terrain.waterliney_f;
	Wicked_Update_Visuals((void*)&t.visuals);
	g.gdefaultwaterheight = oldgdefaultwaterheight;
}

void lua_hidehuds ( void )
{
	g.tabmodehidehuds=1;
}

void lua_showhuds ( void )
{
	g.tabmodehidehuds=0;
}

void lua_freezeai ( void )
{
	t.aisystem.processlogic=0;
}

void lua_unfreezeai ( void )
{
	t.aisystem.processlogic=1;
}

void lua_freezeplayer ( void )
{
	// if already called, do not call twice!
	if (t.aisystem.processplayerlogic == 0) return;
	
	// skip player logic (freezing it)
	t.aisystem.processplayerlogic = 0;

	// Store current position to put ensure the player ends up back here after
	if ( ObjectExist(t.aisystem.objectstartindex)==1 )
	{
		t.freezeplayerx = ObjectPositionX(t.aisystem.objectstartindex);
		t.freezeplayery = ObjectPositionY(t.aisystem.objectstartindex);
		t.freezeplayerz = ObjectPositionZ(t.aisystem.objectstartindex);
	}
	else
	{
		t.freezeplayerx = CameraPositionX(0);
		t.freezeplayery = CameraPositionY(0);
		t.freezeplayerz = CameraPositionZ(0);
	}
	t.freezeplayerax = CameraAngleX(0);
	t.freezeplayeray = CameraAngleY(0);
	t.freezeplayeraz = CameraAngleZ(0);
	t.freezeplayercamangy_f = t.camangy_f;
	t.freezeplayerspeed = 0;
	t.freezeplayerposonly = t.v;

	// freeze any animation of third person when player frozen
	if ( t.playercontrol.thirdperson.enabled == 1 ) 
	{
		int iPlayerObjID = t.entityelement[t.playercontrol.thirdperson.charactere].obj;
		if ( iPlayerObjID > 0 )
		{
			if ( ObjectExist(iPlayerObjID)==1 )
			{
				sObject* pObject = g_ObjectList [ iPlayerObjID ];
				t.freezeplayerspeed = pObject->fAnimSpeed*100.00001f;
				SetObjectSpeed ( iPlayerObjID, 0 );
			}
		}
	}
}

void lua_unfreezeplayer ( void )
{
	// if already unfrozen, do not call twice!
	if (t.aisystem.processplayerlogic == 1) return;

	// allow regular player control
	t.aisystem.processplayerlogic = 1;

	//Place player back at the position they were at when lua_freezeplayer was called
	t.terrain.playerx_f = t.freezeplayerx;
	t.terrain.playery_f = t.freezeplayery;
	t.terrain.playerz_f = t.freezeplayerz;
	if (t.freezeplayerposonly == 0)
	{
		t.terrain.playerax_f = t.freezeplayerax;
		t.terrain.playeray_f = t.freezeplayeray;
		t.terrain.playeraz_f = t.freezeplayeraz;
		t.camangy_f = t.freezeplayercamangy_f;
	}

	// Restart character to ensure they don't move
	physics_disableplayer ( );
	physics_setupplayer ( );

	// Deal with third person if needed
	if ( t.playercontrol.thirdperson.enabled == 1 ) 
	{
		// ensure character protagonist is respawned
		t.e=t.playercontrol.thirdperson.charactere;
		entity_lua_spawn_core ( );
		physics_player_thirdpersonreset ( );
	}

	// resume any animation speed of third person when player unfrozen
	if (  t.playercontrol.thirdperson.enabled == 1 ) 
	{
		int iPlayerObjID = t.entityelement[t.playercontrol.thirdperson.charactere].obj;
		if ( iPlayerObjID > 0 )
		{
			if ( ObjectExist(iPlayerObjID)==1 )
			{
				SetObjectSpeed ( iPlayerObjID, t.freezeplayerspeed );
			}
		}
	}

	// ensure we restore pos flag
	t.freezeplayerposonly = 0;
}

void lua_setfreezepositionx ( void ) { t.freezeplayerx = t.v_f; }
void lua_setfreezepositiony ( void ) { t.freezeplayery = t.v_f; }
void lua_setfreezepositionz ( void ) { t.freezeplayerz = t.v_f; }
void lua_setfreezepositionax ( void ) { t.freezeplayerax = t.v_f; }
void lua_setfreezepositionay ( void ) 
{ 
	t.freezeplayeray = t.v_f; 
	t.freezeplayercamangy_f = t.v_f;
}
void lua_setfreezepositionaz ( void ) { t.freezeplayeraz = t.v_f; }
void lua_setprioritytotransporter (void)
{
	t.entityelement[t.e].eleprof.phyalways = t.v;
}
void lua_transporttofreezeposition ( void )
{
	// t.v = 1 = position only, leave camera and player rotation unaffected
	t.freezeplayerposonly = t.v;
	physics_disableplayer ( );
	t.terrain.playerx_f = t.freezeplayerx;
	t.terrain.playery_f = t.freezeplayery;
	t.terrain.playerz_f = t.freezeplayerz;
	if ( t.freezeplayerposonly==0 )
	{
		t.terrain.playerax_f = t.freezeplayerax;
		t.terrain.playeray_f = t.freezeplayeray;
		t.terrain.playeraz_f = t.freezeplayeraz;
			t.camangy_f=t.terrain.playeray_f;
	}
	physics_setupplayer ( );
	ODESetWorldGravity(0, 0, 0, 0);
	if ( t.freezeplayerposonly==0 )
	{
		t.camangx_f = t.freezeplayerax;
		t.camangy_f = t.freezeplayeray;
		t.playercontrol.finalcameraangley_f = t.camangy_f;
	}
	t.freezeplayerposonly = 0;
}

void lua_activatemouse ( void )
{
	g.luaactivatemouse = 1;
}

void lua_deactivatemouse ( void )
{
	g.luaactivatemouse = 0;
}

void lua_setplayerhealthcore ( void )
{
	t.player[t.plrid].health=t.v;
}

void lua_setplayerlives ( void )
{
	t.player[t.plrid].lives=t.v;
}

void lua_removeplayerweapon ( void )
{
	// t.v is slot index (1-10)
	t.ws = t.v;

	// only if valid weapon slot
	if (t.ws >= 1 && t.ws < 12)
	{
		//PE: This could be a armour/spell/other and not a weapon. so check. Problem we cant have t.gunid=0 when we have a weapon.
		if (t.weaponslot[t.ws].got > 0)
		{
			t.gunid = t.weaponslot[t.ws].got;
			if (t.gunid > 0)
			{
				// store ammo before remove from slot
				if (t.ws < 10)
				{
					t.gun[t.gunid].storeammo = t.weaponammo[t.ws];
					t.gun[t.gunid].storeclipammo = t.weaponclipammo[t.ws];
				}
				// clear weapon
				t.weaponindex = t.gunid;
				physics_player_removeweapon();
			}
		}
	}
}

void lua_removeplayerweapons (void)
{
	//  put away weapon if held
	g.autoloadgun = 0;

	//  clear all weapons and ammo (even if not collecte yet, why we are using pref)
	for (t.ws = 1; t.ws < 12; t.ws++)
	{
		t.weaponslot[t.ws].got = 0;
		if(t.ws < 10)
			t.weaponammo[t.ws] = 0;
		t.tgunid = t.weaponslot[t.ws].pref;
		if (t.tgunid > 0)
		{
			t.tpool = g.firemodes[t.tgunid][0].settings.poolindex;
			t.altpool = g.firemodes[t.tgunid][1].settings.poolindex;
			if (t.tpool == 0)
			{
				if (t.ws < 10)
					t.weaponclipammo[t.ws] = 0;
			}
			else
				t.ammopool[t.tpool].ammo = 0;
			if (t.altpool == 0)
			{
				if (t.ws < 10)
					t.weaponclipammo[t.ws + 10] = 0;
			}
			else
				t.ammopool[t.altpool].ammo = 0;
			t.gun[t.tgunid].storeammo = 0;
			t.gun[t.tgunid].storeclipammo = 0;
		}
	}

	// some common resets (as often called when want to reset player)
	t.playercontrol.camerashake_f = 0;
	t.playercontrol.flinchx_f = 0;
	t.playercontrol.flinchy_f = 0;
	t.playercontrol.flinchz_f = 0;
	t.playercontrol.pushforce_f = 0;
}

void lua_disablemusicreset ( void )
{
	t.playercontrol.disablemusicreset=t.v;
}

void lua_musicload ( void )
{
	// load a music track. Takes m and s$
	if ( t.m < 1 || t.m > MUSICSYSTEM_MAXTRACKS  )  return;
	t.tFilePath_s = cstr(GetDir()) + cstr("\\") + t.s_s;
	if (  FileExist(t.tFilePath_s.Get())  ==  0  )  return;

	//  delete current sound if it exists
	t.tSndID = g.musicsoundoffset + t.m - 1;
	if (  SoundExist(t.tSndID)  ==  1 ) 
	{
		StopSound (  t.tSndID );
		DeleteSound (  t.tSndID );
	}

	//  setup new sound
	LoadSound (  t.tFilePath_s.Get(),t.tSndID );
	music_resettrack(t.m);
	t.musictrack[t.m].interval = 0;
	t.musictrack[t.m].length = 0;
}

void lua_musicsetinterval ( void )
{
	// set the interval v for music m
	if ( t.m < 1 || t.m > MUSICSYSTEM_MAXTRACKS  )  return;
	t.musictrack[t.m].interval = t.v;
}

void lua_musicsetlength ( void )
{
	// set the length v for music m
	if ( t.m < 1 || t.m > MUSICSYSTEM_MAXTRACKS  )  return;
	t.musictrack[t.m].length = t.v;
}

void lua_musicstop ( void )
{
	// stops any music currently playing
	music_stopall(g.musicsystem.fadetime);
}

void lua_musicplayinstant ( void )
{
	// stop any current music and play m, fading in over period musicsystem.fadetime
	if ( t.m < 1 || t.m > MUSICSYSTEM_MAXTRACKS  )  return;
	if ( SoundExist(g.musicsoundoffset + t.m - 1)  ==  0  )  return;
	if ( t.musictrack[t.m].state  ==  1  )  return;
	music_stopall(0);
	music_play(t.m,g.musicsystem.fadetime);
}

void lua_musicplayfade ( void )
{
	// fade out any playing music and fade in m over period musicsystem.fadetime
	if (  t.m < 1 || t.m > MUSICSYSTEM_MAXTRACKS  )  return;
	if (  SoundExist(g.musicsoundoffset + t.m - 1)  ==  0  )  return;
	if (  t.musictrack[t.m].state  ==  1  )  return;
	music_stopall(g.musicsystem.fadetime*3);
	music_play(t.m,g.musicsystem.fadetime);
}

void lua_musicplaycue ( void )
{
	// find the currently playing track and tell it to stop and play m at it's next interval
	if (  t.m < 1 || t.m > MUSICSYSTEM_MAXTRACKS  )  return;
	if (  SoundExist(g.musicsoundoffset + t.m - 1)  ==  0  )  return;
	if (  t.musictrack[t.m].state  ==  1  )  return;
	for ( t.tSearch = 1 ; t.tSearch<=  MUSICSYSTEM_MAXTRACKS; t.tSearch++ )
	{
		if (  t.musictrack[t.tSearch].state  ==  1 ) 
		{
			t.musictrack[t.tSearch].cuetrack = t.m;
			t.musictrack[t.tSearch].cuefade = g.musicsystem.fadetime;
		}
	}
}

void lua_musicplaytime ( void )
{
	// plays the track m for v amount of time, before returning to the default track
	if ( t.m < 1 || t.m > MUSICSYSTEM_MAXTRACKS  )  return;
	if ( SoundExist(g.musicsoundoffset + t.m - 1)  ==  0  )  return;
	t.musictrack[t.m].playtimestamp = Timer();
	t.musictrack[t.m].playtime = t.v;
	t.musictrack[t.m].playtimefade = g.musicsystem.fadetime;

	//  if already playing, updating the timing data was enough
	if (  t.musictrack[t.m].state  ==  1  )  return;
	lua_musicplayfade ( );
}

void lua_musicplaytimecue ( void )
{
	// plays the track m for v amount of time, before returning to the default track, using the timing interval system
	if ( t.m < 1 || t.m > MUSICSYSTEM_MAXTRACKS  )  return;
	if ( SoundExist(g.musicsoundoffset + t.m - 1)  ==  0  )  return;
	t.musictrack[t.m].playtimestamp = Timer();
	t.musictrack[t.m].playtime = t.v;
	t.musictrack[t.m].playtimefade = g.musicsystem.fadetime;

	//  if not playing, set it to play
	if ( t.musictrack[t.m].state != 1 ) lua_musicplaycue ( );

	//  our track is now cued to play, but we need to cue the default track to come in later
	t.musictrack[t.m].cuetrack = g.musicsystem.default;
	if ( g.musicsystem.default > 0 ) 
	{
		t.musictrack[t.m].cuefade = g.musicsystem.fadetime;
	}
}

void lua_musicsetvolume ( void )
{
	// sets the global music volume to v and tells the playing track to fade to v in time musicsystem.fadetime
	if ( t.v < 0  )  t.v  =  0;
	if ( t.v > 100  )  t.v  =  100;
	if ( t.v  ==  g.musicsystem.percentageVolume  )  return;
	g.musicsystem.percentageVolume = t.v;
	music_fadeAllMusicToNewVolume ( );
}

void lua_musicsetdefault ( void )
{
	// sets the default music track m to return to after another track is played for a finite amount of time
	if ( t.m < 1 || t.m > MUSICSYSTEM_MAXTRACKS  )  return;
	g.musicsystem.default = t.m;
}

void lua_musicsetfadetime ( void )
{
	// sets the global fadetime for all subsequent operations that use a fade time
	if ( t.v < 0  )  t.v  =  0;
	g.musicsystem.fadetime = t.v;
}

//
// particles
//

void lua_startparticleemitter ( void )
{
	// takes e
	if ( t.entityelement[t.e].particleemitterid == 0 ) 
	{
		ravey_particles_get_free_emitter ( );
		if (  t.tResult>0 ) 
		{
			t.entityelement[t.e].particleemitterid=t.tResult;
			g.tEmitter.id = t.tResult;
			g.tEmitter.emitterLife = 0;
			g.tEmitter.parentObject = t.entityelement[t.e].obj;
			g.tEmitter.parentLimb = 0;
			g.tEmitter.isAnObjectEmitter = 0;
			g.tEmitter.imageNumber = RAVEY_PARTICLES_IMAGETYPE_LIGHTSMOKE + g.particlesimageoffset;
			g.tEmitter.isAnimated = 1;
			g.tEmitter.animationSpeed = 1/64.0;
			g.tEmitter.isLooping = 1;
			g.tEmitter.frameCount = 64;
			g.tEmitter.startFrame = 0;
			g.tEmitter.endFrame = 63;
			g.tEmitter.startsOffRandomAngle = 1;
			g.tEmitter.offsetMinX = -2;
			g.tEmitter.offsetMinY = -2;
			g.tEmitter.offsetMinZ = -2;
			g.tEmitter.offsetMaxX = 2;
			g.tEmitter.offsetMaxY = 2;
			g.tEmitter.offsetMaxZ = 2;
			g.tEmitter.scaleStartMin = 15;
			g.tEmitter.scaleStartMax = 20;
			g.tEmitter.scaleEndMin = 90;
			g.tEmitter.scaleEndMax = 100;
			g.tEmitter.movementSpeedMinX = -0.1f;
			g.tEmitter.movementSpeedMinY = -0.1f;
			g.tEmitter.movementSpeedMinZ = -0.1f;
			g.tEmitter.movementSpeedMaxX = 0.1f;
			g.tEmitter.movementSpeedMaxY = 0.1f;
			g.tEmitter.movementSpeedMaxZ = 0.1f;
			g.tEmitter.rotateSpeedMinZ = -0.1f;
			g.tEmitter.rotateSpeedMaxZ = 0.1f;
			g.tEmitter.startGravity = 0;
			g.tEmitter.endGravity = 0;
			g.tEmitter.lifeMin = 1000;
			g.tEmitter.lifeMax = 2000;
			g.tEmitter.alphaStartMin = 40;
			g.tEmitter.alphaStartMax = 75;
			g.tEmitter.alphaEndMin = 0;
			g.tEmitter.alphaEndMax = 0;
			g.tEmitter.frequency = 25;
			ravey_particles_add_emitter ( );
		}
	}
}

void lua_stopparticleemitter ( void )
{
	//  takes e
	if (  t.entityelement[t.e].particleemitterid>0 ) 
	{
		t.tRaveyParticlesEmitterID=t.entityelement[t.e].particleemitterid;
		ravey_particles_delete_emitter ( );
		t.entityelement[t.e].particleemitterid=0;
	}
}

// 
//  Prompts and Images
// 

void lua_loadimages ( void )
{
	image_setlegacyimageloading(true);
	//  takes v,s$
	if (  PathExist( cstr(cstr("scriptbank\\images\\")+t.s_s).Get() ) == 1 ) 
	{
		t.tolddir_s=GetDir();
		SetDir (  cstr(cstr("scriptbank\\images\\")+t.s_s).Get() );
		for ( t.t = 0 ; t.t<=  99; t.t++ )
		{
			t.tfile_s=cstr(Right(Str(1000+t.t),3))+".png";
			if (  FileExist(t.tfile_s.Get()) == 1 ) 
			{
				SetMipmapNum(1); //PE: mipmaps not needed.
				LoadImage (  t.tfile_s.Get(),g.promptimageimageoffset+t.v+t.t );
				SetMipmapNum(-1); 
			}
			else
			{
				break;
			}
		}
		SetDir (  t.tolddir_s.Get() );
	}
	image_setlegacyimageloading(false);
return;

}

void lua_setimagepositionx ( void )
{
	t.promptimage.x=t.v_f;
return;

}

void lua_setimagepositiony ( void )
{
	t.promptimage.y=t.v_f;
return;

}

void lua_setimagealignment ( void )
{
	t.promptimage.alignment=t.v;
return;

}

void lua_showimage ( void )
{
	t.promptimage.img=g.promptimageimageoffset+t.v;
	t.promptimage.show=1;
}

void lua_hideimage ( void )
{
	t.promptimage.show=0;
}

//
// MENU PAGE COMMANDS
//

void lua_startgame ( void )
{
	// START GAME
	t.game.levelloop=1;
	t.game.titleloop=0;
	strcpy ( t.game.pSwitchToPage, "" );
}
void lua_loadgame ( void )
{
	// TODO
}
void lua_savegame ( void )
{
	// TODO
}
void lua_quitgame ( void )
{
	//  EXIT TO WINDOWS
	t.game.levelloop=0;
	t.game.masterloop=0;
	t.game.titleloop=0;
	strcpy ( t.game.pSwitchToPage, "" );
}
void lua_leavegame ( void )
{
	t.game.titleloop=0;
	strcpy ( t.game.pSwitchToPage, "" );
	mp_quitGame ( );

	// ensure IMGUI does not attempt to render to wicked during resource shifting
	extern int iBlockRenderingForFrames;
	iBlockRenderingForFrames = 2;
}
void lua_resumegame ( void )
{
	t.game.titleloop=0;
	strcpy ( t.game.pSwitchToPage, "" );
	//PE: Need a frame to call _free.
	extern int iBlockRenderingForFrames;
	iBlockRenderingForFrames = 2;
	// and ensure no HUDs on return to game
	t.game.activeStoryboardScreen = -1;
}
void lua_switchpage ( void )
{
	// SWITCH TO NEW LUA PAGE
	t.game.titleloop=0;
	strcpy ( t.game.pSwitchToPage, t.s_s.Get() );
	//PE: We need 2 frames when switching page, 1 that call "_free_ and one that call "_init" on new page.
	extern int iBlockRenderingForFrames;
	iBlockRenderingForFrames = 2;

}
void lua_switchpageback ( void )
{
	t.game.titleloop=0;
	strcpy ( t.game.pSwitchToPage, "-1" );
	//PE: We need 2 frames when switching page, 1 that call "_free_ and one that call "_init" on new page.
	extern int iBlockRenderingForFrames;
	iBlockRenderingForFrames = 2;
}
void lua_levelfilenametoload ( void )
{
	strcpy ( t.game.pAdvanceWarningOfLevelFilename, t.s_s.Get() );
}
void lua_triggerfadein ( void )
{
	t.postprocessings.fadeinvalue_f = 0;
}
void lua_wingame (void)
{
	// send player to connected win screen
	t.game.gameloop = 0;
	t.game.levelloop = 0;
	strcpy (t.game.pSwitchToPage, "");
	strcpy (t.game.pAdvanceWarningOfLevelFilename, "");
	t.game.jumplevel_s = "";
	t.game.lostthegame = 0;
}
void lua_losegame (void)
{
	// send player to connected lose screen
	t.game.gameloop = 0;
	t.game.levelloop = 0;
	strcpy (t.game.pSwitchToPage, "");
	strcpy (t.game.pAdvanceWarningOfLevelFilename, "");
	t.game.jumplevel_s = "";
	t.game.lostthegame = 1;
}

void lua_setgamequality ( void )
{
	g.titlesettings.graphicsettingslevel = t.v;
	titles_immediateupdategraphics ( );

	if (g.titlesettings.graphicsettingslevel >= 1 && g.titlesettings.graphicsettingslevel <= 4)
	{
		static bool graphicsettings_changed = false;
		//PE: If changed away from highest (user settings) always update from now on.
		if (g.titlesettings.graphicsettingslevel != 3)
			graphicsettings_changed = true;
		//PE: Only change if player have changed the settings. else use "level designer" settings.
		if(graphicsettings_changed)
			SetGlobalGraphicsSettings( g.titlesettings.graphicsettingslevel - 1 );
	}

}
void lua_setplayerfov ( void )
{
	// ZJ: Replaced 100 with 114 to limit the FOV so you can't see the ends of guns.
	// Would probably be better to allow editing the placement of the arms and guns on screen, rather than limiting fov
	//LB: only call massive FPS hungry update if FOV does indeed change!
	if (g_fLastKnownFOVin != t.v)
	{
		g_fLastKnownFOVin = t.v;
		t.visuals.CameraFOV_f = (20 + ((g_fLastKnownFOVin + 0.0) / 114.0)*180.0) / t.visuals.CameraASPECT_f;
		t.visuals.refreshshaders = 1;
		visuals_loop ();
	}
}
void lua_setgamesoundvolume ( void )
{
	t.gamesounds.sounds  = t.v;
	titles_immediateupdatesound();
}
void lua_setgamemusicvolume ( void )
{
	t.gamesounds.music  = t.v;
	titles_immediateupdatesound();
}
void lua_setloadingresource ( void )
{
	// slot 0 holds the count
	int iSlots = sizeof(t.loadingresource) / sizeof(t.loadingresource[0]);
	if ( t.e < 0 || t.e >= iSlots ) return;
	int iValue = t.v;
	if ( t.e == 0 && iValue > iSlots - 1 ) iValue = iSlots - 1;
	t.loadingresource[t.e] = iValue;
}

// test game sky before the first SetSkyTo, and the last one it set
int g_iLuaSkyEditorIndex = -1;
cstr g_sLuaSkyEditorName = "";
int g_iLuaSkySetIndex = -1;

void lua_set_sky(void)
{
	int index = -1;
	for (int i = 0; i <= ArrayCount(t.skybank_s); i++) 
	{
		if (t.skybank_s[i].Lower()==t.s_s.Lower()) 
		{
			index = i;
			break;
		}
	}
	if (index != -1) 
	{
		//Only if not the same sky.
		if ( t.visuals.skyindex != index )
		{
			if ( g_iLuaSkyEditorIndex == -1 )
			{
				g_iLuaSkyEditorIndex = t.visuals.skyindex;
				g_sLuaSkyEditorName = t.visuals.sky_s;
			}
			g_iLuaSkySetIndex = index;
			t.visuals.skyindex = index;
			t.visuals.refreshskysettingsfromlua = true;
			t.visuals.refreshskysettings = 1;
			t.visuals.refreshshaders = 1;
		}
	}
}
