// Copyright 1998-2018 Epic Games, Inc. All Rights Reserved.

#include "EngineAnalytics.h"
#include "Misc/Guid.h"
#include "Stats/Stats.h"
#include "Misc/ConfigCacheIni.h"
#include "EngineGlobals.h"
#include "Engine/Engine.h"
#include "Misc/EngineBuildSettings.h"
#include "AnalyticsBuildType.h"
#include "AnalyticsEventAttribute.h"
// #include "IAnalyticsProviderET.h"  // DISABLED - HTTP crash workaround
// #include "AnalyticsET.h"  // DISABLED - HTTP crash workaround
#include "GeneralProjectSettings.h"
#include "EngineSessionManager.h"
#include "Misc/EngineVersion.h"
#include "RHI.h"

bool FEngineAnalytics::bIsInitialized;
bool FEngineAnalytics::bIsEditorRun;
bool FEngineAnalytics::bIsGameRun;
TSharedPtr<IAnalyticsProvider> FEngineAnalytics::Analytics;  // Changed from IAnalyticsProviderET
TSharedPtr<FEngineSessionManager> FEngineAnalytics::SessionManager;

/**
 * Get analytics pointer
 */
IAnalyticsProvider& FEngineAnalytics::GetProvider()
{
	checkf(bIsInitialized && IsAvailable(), TEXT("FEngineAnalytics::GetProvider called outside of Initialize/Shutdown."));
	return *Analytics.Get();
}

void FEngineAnalytics::Initialize()
{
	// Analytics disabled due to HTTP.dll crashes
	bIsInitialized = false;
	bIsEditorRun = false;
	bIsGameRun = false;
}

void FEngineAnalytics::Shutdown(bool bIsEngineShutdown)
{
	ensure(!Analytics.IsValid() || Analytics.IsUnique());
	Analytics.Reset();
	bIsInitialized = false;

	if (SessionManager.IsValid() && bIsEngineShutdown)
	{
		SessionManager->Shutdown();
		SessionManager.Reset();
	}
}

void FEngineAnalytics::Tick(float DeltaTime)
{
	QUICK_SCOPE_CYCLE_COUNTER(STAT_FEngineAnalytics_Tick);

	if (SessionManager.IsValid())
	{
		SessionManager->Tick(DeltaTime);
	}
}
