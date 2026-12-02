// Copyright (c) 2021 LootLocker

#include "ServerAPI/LootLockerServerPublisherAccountRequest.h"

#include "LootLockerServerEndpoints.h"
#include "LootLockerServerHttpClient.h"
#include "Utils/LootLockerServerUtilities.h"

namespace
{
    // The publisher-account routes sit at the domain root rather than under /server or /client, and several
    // optional fields must be omitted rather than sent as their zero value. The bodies are therefore
    // serialized by hand.

    FString ScopeKindToWire(const ELootLockerServerPublisherAccountScopeKind Kind)
    {
        switch (Kind)
        {
        case ELootLockerServerPublisherAccountScopeKind::Publisher:
            return TEXT("publisher");
        case ELootLockerServerPublisherAccountScopeKind::Franchise:
            return TEXT("franchise");
        default:
            return FString();
        }
    }

    FString LoginRequestToJsonString(const FLootLockerServerPublisherAccountLoginRequest& Request)
    {
        const TSharedRef<FJsonObject> JsonObject = MakeShared<FJsonObject>();
        JsonObject->SetNumberField(TEXT("game_id"), static_cast<double>(Request.Game_id));
        JsonObject->SetStringField(TEXT("email"), Request.Email);
        JsonObject->SetStringField(TEXT("password"), Request.Password);

        const FString ScopeKind = ScopeKindToWire(Request.Scope_kind);
        if (!ScopeKind.IsEmpty())
        {
            JsonObject->SetStringField(TEXT("scope_kind"), ScopeKind);
        }

        if (Request.Scope_id != 0)
        {
            JsonObject->SetNumberField(TEXT("scope_id"), static_cast<double>(Request.Scope_id));
        }

        return LootLockerServerUtilities::FStringFromJsonObject(JsonObject);
    }

    FString ExchangeSessionRequestToJsonString(const FLootLockerServerPublisherAccountExchangeSessionRequest& Request)
    {
        const TSharedRef<FJsonObject> JsonObject = MakeShared<FJsonObject>();
        JsonObject->SetNumberField(TEXT("game_id"), static_cast<double>(Request.Game_id));
        JsonObject->SetStringField(TEXT("token"), Request.Token);

        // Omitted rather than sent empty: the server refuses a version it cannot parse, and an empty string is
        // not the same as no version at all.
        if (!Request.Game_version.IsEmpty())
        {
            JsonObject->SetStringField(TEXT("game_version"), Request.Game_version);
        }

        return LootLockerServerUtilities::FStringFromJsonObject(JsonObject);
    }

    FString TokenOnlyRequestToJsonString(const FString& Token)
    {
        const TSharedRef<FJsonObject> JsonObject = MakeShared<FJsonObject>();
        JsonObject->SetStringField(TEXT("token"), Token);
        return LootLockerServerUtilities::FStringFromJsonObject(JsonObject);
    }

    FString CompleteLeaseRequestToJsonString(const FLootLockerServerPublisherAccountCompleteLeaseRequest& Request)
    {
        const TSharedRef<FJsonObject> JsonObject = MakeShared<FJsonObject>();
        JsonObject->SetStringField(TEXT("lease_code"), Request.Lease_code);
        JsonObject->SetStringField(TEXT("token"), Request.Token);

        if (!Request.Nonce.IsEmpty())
        {
            JsonObject->SetStringField(TEXT("nonce"), Request.Nonce);
        }

        return LootLockerServerUtilities::FStringFromJsonObject(JsonObject);
    }
}

ULootLockerServerPublisherAccountRequest::ULootLockerServerPublisherAccountRequest()
{
}

FString ULootLockerServerPublisherAccountRequest::PublisherAccountLogin(const FLootLockerServerPublisherAccountLoginRequest& Request, const FLootLockerServerPublisherAccountSessionResponseDelegate& OnCompletedRequest)
{
    FString ContentString = LoginRequestToJsonString(Request);
    return ULootLockerServerHttpClient::SendRawRequest<FLootLockerServerPublisherAccountSessionResponse>(
        ContentString,
        ULootLockerServerEndpoints::PublisherAccountLogin,
        {},
        {},
        OnCompletedRequest);
}

FString ULootLockerServerPublisherAccountRequest::PublisherAccountExchangeSession(const FLootLockerServerPublisherAccountExchangeSessionRequest& Request, const FLootLockerServerPublisherAccountExchangeSessionResponseDelegate& OnCompletedRequest)
{
    FString ContentString = ExchangeSessionRequestToJsonString(Request);
    return ULootLockerServerHttpClient::SendRawRequest<FLootLockerServerPublisherAccountExchangeSessionResponse>(
        ContentString,
        ULootLockerServerEndpoints::PublisherAccountExchangeSession,
        {},
        {},
        OnCompletedRequest);
}

FString ULootLockerServerPublisherAccountRequest::PublisherAccountRevokeSession(const FString& PublisherToken, const FLootLockerServerResponseCallback& OnCompletedRequest)
{
    FString ContentString = TokenOnlyRequestToJsonString(PublisherToken);
    return ULootLockerServerHttpClient::SendRawRequest<FLootLockerServerResponse>(
        ContentString,
        ULootLockerServerEndpoints::PublisherAccountRevokeSession,
        {},
        {},
        OnCompletedRequest);
}

FString ULootLockerServerPublisherAccountRequest::PublisherAccountListSessions(const FString& PublisherToken, const FLootLockerServerPublisherAccountListSessionsResponseDelegate& OnCompletedRequest)
{
    FString ContentString = TokenOnlyRequestToJsonString(PublisherToken);
    return ULootLockerServerHttpClient::SendRawRequest<FLootLockerServerPublisherAccountListSessionsResponse>(
        ContentString,
        ULootLockerServerEndpoints::PublisherAccountListSessions,
        {},
        {},
        OnCompletedRequest);
}

FString ULootLockerServerPublisherAccountRequest::PublisherAccountCompleteLease(const FLootLockerServerPublisherAccountCompleteLeaseRequest& Request, const FLootLockerServerPublisherAccountCompleteLeaseResponseDelegate& OnCompletedRequest)
{
    FString ContentString = CompleteLeaseRequestToJsonString(Request);
    return ULootLockerServerHttpClient::SendRawRequest<FLootLockerServerPublisherAccountCompleteLeaseResponse>(
        ContentString,
        ULootLockerServerEndpoints::PublisherAccountCompleteLease,
        {},
        {},
        OnCompletedRequest);
}
