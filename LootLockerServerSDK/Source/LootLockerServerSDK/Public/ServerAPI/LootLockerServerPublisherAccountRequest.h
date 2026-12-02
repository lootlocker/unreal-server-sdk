// Copyright (c) 2021 LootLocker

#pragma once

#include "CoreMinimal.h"
#include "LootLockerServerResponse.h"
#include "LootLockerServerPublisherAccountRequest.generated.h"

//==================================================
// Data Definitions
//==================================================

/**
 * The login a publisher-account request is made through.
 *
 * Publisher is the publisher's own login and covers every game of the publisher. Franchise is the login of
 * one account scope and requires a scope id.
 */
UENUM(BlueprintType)
enum class ELootLockerServerPublisherAccountScopeKind : uint8
{
    /** Omit the scope entirely. The server treats this as the publisher login. */
    NotSet = 0 UMETA(DisplayName = "Not Set"),
    /** The publisher's own login. Takes no scope id. */
    Publisher = 1 UMETA(DisplayName = "Publisher"),
    /** One franchise login of the publisher. Requires a scope id. */
    Franchise = 2 UMETA(DisplayName = "Franchise"),
};

//==================================================
// Request Definitions
//==================================================

/**
 * Signs in to a publisher account and issues a publisher session.
 */
USTRUCT(BlueprintType)
struct FLootLockerServerPublisherAccountLoginRequest
{
    GENERATED_BODY()

    /** The legacy id of any game owned by the publisher. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LootLockerServer")
    int64 Game_id = 0;

    /** The account email address. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LootLockerServer")
    FString Email = "";

    /** The account password. 8 to 72 bytes. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LootLockerServer")
    FString Password = "";

    /** Optional: The login to sign in through, publisher or franchise. Leave empty for the publisher login. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LootLockerServer")
    ELootLockerServerPublisherAccountScopeKind Scope_kind = ELootLockerServerPublisherAccountScopeKind::NotSet;

    /** Optional: The account scope id of a franchise login. Required with Scope_kind = Franchise. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LootLockerServer")
    int64 Scope_id = 0;
};

/**
 * Exchanges a publisher session for a game session.
 */
USTRUCT(BlueprintType)
struct FLootLockerServerPublisherAccountExchangeSessionRequest
{
    GENERATED_BODY()

    /** The legacy id of the game to open a player session in. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LootLockerServer")
    int64 Game_id = 0;

    /** The publisher session token from login. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LootLockerServer")
    FString Token = "";

    /** Optional: The game version to record on the player session. Must be numeric dot-separated. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LootLockerServer")
    FString Game_version = "";
};

/**
 * Revokes a publisher session and every game session it minted.
 */
USTRUCT(BlueprintType)
struct FLootLockerServerPublisherAccountTokenRequest
{
    GENERATED_BODY()

    /** The publisher session token from login. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LootLockerServer")
    FString Token = "";
};

/**
 * Completes a remote-login lease with a signed-in publisher session.
 */
USTRUCT(BlueprintType)
struct FLootLockerServerPublisherAccountCompleteLeaseRequest
{
    GENERATED_BODY()

    /** The lease code the redirect URL carried. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LootLockerServer")
    FString Lease_code = "";

    /** The publisher session token from login. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LootLockerServer")
    FString Token = "";

    /** Optional: The lease's nonce, as a cross-check. */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LootLockerServer")
    FString Nonce = "";
};

//==================================================
// Response Definitions
//==================================================

/**
 * A publisher session: the token, the publisher it acts for, and the login it was minted through.
 */
USTRUCT(BlueprintType)
struct FLootLockerServerPublisherAccountSessionResponse : public FLootLockerServerResponse
{
    GENERATED_BODY()

    /**
     * The opaque publisher session token. Send it on exchange, revoke, list and lease. Never log it.
     */
    UPROPERTY(BlueprintReadWrite, Category = "LootLockerServer")
    FString Token = "";

    /** The organisation id the session acts for. */
    UPROPERTY(BlueprintReadWrite, Category = "LootLockerServer")
    int64 Publisher_id = 0;

    /** The login the session acts for: publisher or franchise. */
    UPROPERTY(BlueprintReadWrite, Category = "LootLockerServer")
    ELootLockerServerPublisherAccountScopeKind Scope_kind = ELootLockerServerPublisherAccountScopeKind::NotSet;

    /** The organisation id for a publisher session, the account scope id for a franchise session. */
    UPROPERTY(BlueprintReadWrite, Category = "LootLockerServer")
    int64 Scope_id = 0;
};

/**
 * The game session a publisher session was exchanged for.
 */
USTRUCT(BlueprintType)
struct FLootLockerServerPublisherAccountExchangeSessionResponse : public FLootLockerServerResponse
{
    GENERATED_BODY()

    /** The game session token. */
    UPROPERTY(BlueprintReadWrite, Category = "LootLockerServer")
    FString Token = "";

    /** The game the session belongs to. */
    UPROPERTY(BlueprintReadWrite, Category = "LootLockerServer")
    int64 Game_id = 0;

    /** The legacy player id. */
    UPROPERTY(BlueprintReadWrite, Category = "LootLockerServer")
    int64 Player_id = 0;

    /** The player's ULID. */
    UPROPERTY(BlueprintReadWrite, Category = "LootLockerServer")
    FString Player_ulid = "";

    /** The identity ULID that joins this player to the publisher account. */
    UPROPERTY(BlueprintReadWrite, Category = "LootLockerServer")
    FString Identity_id = "";

    /** True when the player was created by this exchange. */
    UPROPERTY(BlueprintReadWrite, Category = "LootLockerServer")
    bool Is_new = false;
};

/**
 * One game session a publisher session minted.
 */
USTRUCT(BlueprintType)
struct FLootLockerServerPublisherAccountGameSession
{
    GENERATED_BODY()

    /** The game the session belongs to. */
    UPROPERTY(BlueprintReadWrite, Category = "LootLockerServer")
    int64 Game_id = 0;

    /** The legacy player id. */
    UPROPERTY(BlueprintReadWrite, Category = "LootLockerServer")
    int64 Player_id = 0;

    /** The game session's start time, as the session store wrote it. */
    UPROPERTY(BlueprintReadWrite, Category = "LootLockerServer")
    FDateTime Started_at = FDateTime(0);

    /** The last time the game session was touched. */
    UPROPERTY(BlueprintReadWrite, Category = "LootLockerServer")
    FDateTime Last_seen = FDateTime(0);
};

/**
 * One live publisher session of the caller.
 */
USTRUCT(BlueprintType)
struct FLootLockerServerPublisherAccountSession
{
    GENERATED_BODY()

    /** The publisher the session belongs to. */
    UPROPERTY(BlueprintReadWrite, Category = "LootLockerServer")
    int64 Publisher_id = 0;

    /** The scope kind stamped on the session at login. */
    UPROPERTY(BlueprintReadWrite, Category = "LootLockerServer")
    ELootLockerServerPublisherAccountScopeKind Scope_kind = ELootLockerServerPublisherAccountScopeKind::NotSet;

    /** The publisher id for a publisher scope, the franchise scope id otherwise. */
    UPROPERTY(BlueprintReadWrite, Category = "LootLockerServer")
    int64 Scope_id = 0;

    /** The live game sessions this publisher session minted. */
    UPROPERTY(BlueprintReadWrite, Category = "LootLockerServer")
    TArray<FLootLockerServerPublisherAccountGameSession> Game_sessions;
};

/**
 * The caller's live publisher sessions.
 */
USTRUCT(BlueprintType)
struct FLootLockerServerPublisherAccountListSessionsResponse : public FLootLockerServerResponse
{
    GENERATED_BODY()

    /** One entry per live publisher session of the caller's identity. */
    UPROPERTY(BlueprintReadWrite, Category = "LootLockerServer")
    TArray<FLootLockerServerPublisherAccountSession> Sessions;
};

/**
 * The answer to completing a remote-login lease.
 */
USTRUCT(BlueprintType)
struct FLootLockerServerPublisherAccountCompleteLeaseResponse : public FLootLockerServerResponse
{
    GENERATED_BODY()

    /** The game the lease belongs to: the game to return to. */
    UPROPERTY(BlueprintReadWrite, Category = "LootLockerServer")
    int64 Game_id = 0;

    /** True when completing the lease created this player. */
    UPROPERTY(BlueprintReadWrite, Category = "LootLockerServer")
    bool Is_new = false;
};

//==================================================
// C++ Delegate Definitions
//==================================================
/** C++ response delegate for a publisher session. */
DECLARE_DELEGATE_OneParam(FLootLockerServerPublisherAccountSessionResponseDelegate, FLootLockerServerPublisherAccountSessionResponse);
/** C++ response delegate for a publisher-account game session exchange. */
DECLARE_DELEGATE_OneParam(FLootLockerServerPublisherAccountExchangeSessionResponseDelegate, FLootLockerServerPublisherAccountExchangeSessionResponse);
/** C++ response delegate for listing a caller's publisher sessions. */
DECLARE_DELEGATE_OneParam(FLootLockerServerPublisherAccountListSessionsResponseDelegate, FLootLockerServerPublisherAccountListSessionsResponse);
/** C++ response delegate for completing a remote-login lease. */
DECLARE_DELEGATE_OneParam(FLootLockerServerPublisherAccountCompleteLeaseResponseDelegate, FLootLockerServerPublisherAccountCompleteLeaseResponse);

//==================================================
// Interface Definition
//==================================================

/**
 * The publisher-account surface a trusted backend drives on a player's behalf.
 *
 * Signup and the emailed-token flows are interactive and stay out of the server SDK: a backend signs a player
 * in with a credential it already holds, exchanges the publisher session for a game session, and can revoke
 * or list it.
 */
UCLASS()
class LOOTLOCKERSERVERSDK_API ULootLockerServerPublisherAccountRequest : public UObject
{
    GENERATED_BODY()

public:
    ULootLockerServerPublisherAccountRequest();

    static FString PublisherAccountLogin(const FLootLockerServerPublisherAccountLoginRequest& Request, const FLootLockerServerPublisherAccountSessionResponseDelegate& OnCompletedRequest);
    static FString PublisherAccountExchangeSession(const FLootLockerServerPublisherAccountExchangeSessionRequest& Request, const FLootLockerServerPublisherAccountExchangeSessionResponseDelegate& OnCompletedRequest);
    static FString PublisherAccountRevokeSession(const FString& PublisherToken, const FLootLockerServerResponseCallback& OnCompletedRequest);
    static FString PublisherAccountListSessions(const FString& PublisherToken, const FLootLockerServerPublisherAccountListSessionsResponseDelegate& OnCompletedRequest);
    static FString PublisherAccountCompleteLease(const FLootLockerServerPublisherAccountCompleteLeaseRequest& Request, const FLootLockerServerPublisherAccountCompleteLeaseResponseDelegate& OnCompletedRequest);
};
