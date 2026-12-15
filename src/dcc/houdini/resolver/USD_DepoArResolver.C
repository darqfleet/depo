#include "USD_DepoArResolver.h"
#include <UT/UT_DirUtil.h>
#include <SYS/SYS_Hash.h>
#include <iostream>
#include <pxr/usd/ar/assetInfo.h>
#include <pxr/usd/ar/defineResolverContext.h>
#include <pxr/usd/ar/defineResolver.h>
#include "pxr/usd/ar/filesystemAsset.h"
#include "pxr/usd/ar/filesystemWritableAsset.h"
#include <pxr/usd/ar/resolverContext.h>
#include <pxr/base/arch/fileSystem.h>
#include <pxr/base/arch/systemInfo.h>
#include <pxr/base/tf/getenv.h>
#include <pxr/base/tf/fileUtils.h>
#include <pxr/base/tf/stringUtils.h>
#include <pxr/base/tf/pathUtils.h>
#include <pxr/base/tf/stringUtils.h>
#include <pxr/base/tf/diagnostic.h>
#include <pxr/base/vt/value.h>
#include <string>

PXR_NAMESPACE_OPEN_SCOPE
    AR_DEFINE_RESOLVER(USD_DepoArResolver, ArResolver);

#define DEPO_PREFIX "depo:"
#define DEPO_PREFIX_LEN 5

    // NOTE: this doesn't quite work... This initialization code is only run when
    // the plugin is loaded by USD, which only happens when USD is asked to read
    // or write a "tmp:" URI. But by that point, Houdini may have already tried to
    // process a "tmp:" prefixed path without knowing that it represents a full
    // path. So this call to UTaddAbsolutePathPrefix should actually be added to
    // a separate Houdini plugin that gets loaded as soon as Houdini starts, rather
    // than waiting until USD decides to load this plugin.
    static bool theUtInit = []
    {
        UTaddAbsolutePathPrefix(DEPO_PREFIX);
        return true;
    }();

    // ============================================================================

    namespace
    {
        class USD_DepoResolverContext
        {
        public:
            USD_DepoResolverContext()
            {
            }

            USD_DepoResolverContext(const std::string& tmpdir)
                : myTmpDir(tmpdir)
            {
            }

            bool operator<(const USD_DepoResolverContext& rhs) const
            {
                return myTmpDir < rhs.myTmpDir;
            }

            bool operator==(const USD_DepoResolverContext& rhs) const
            {
                return myTmpDir == rhs.myTmpDir;
            }

            bool operator!=(const USD_DepoResolverContext& rhs) const
            {
                return myTmpDir != rhs.myTmpDir;
            }

            const std::string& getTmpDir() const
            {
                return myTmpDir;
            }

        private:
            std::string myTmpDir;
        };

        size_t hash_value(const USD_DepoResolverContext& context)
        {
            size_t hash = SYShash(context.getTmpDir());

            return hash;
        }
    };

    AR_DECLARE_RESOLVER_CONTEXT(USD_DepoResolverContext);



    USD_DepoArResolver::USD_DepoArResolver()
    {
    }

    USD_DepoArResolver::~USD_DepoArResolver()
    {
    }

    std::string USD_DepoArResolver::_CreateIdentifier(
        const std::string& assetPath,
        const ArResolvedPath& anchorAssetPath) const
    {
        std::cout << "Depo identifier" << std::endl;
        // Ar will call this function if either assetPath or anchorAssetPath
        // have a URI scheme that is associated with this resolver.
        if (assetPath.empty())
        {
            return assetPath;
        }

        if (!anchorAssetPath)
        {
            return assetPath;
        }

        // If assetPath has a URI scheme it must be an absolute URI so we
        // just return the normalized URI as the asset's identifier.
        if (assetPath.length() > DEPO_PREFIX_LEN &&
            assetPath.substr(0, DEPO_PREFIX_LEN).compare(DEPO_PREFIX) == 0)
        {
            std::cout << "assetPath: " << assetPath.substr(DEPO_PREFIX_LEN) << std::endl;
            return assetPath;
        }

        // Otherwise anchor assetPath to anchorAssetPath and return the
        // normalized URI.
        return TfStringCatPaths(anchorAssetPath, assetPath);
    }

    std::string USD_DepoArResolver::_CreateIdentifierForNewAsset(
        const std::string& assetPath,
        const ArResolvedPath& anchorAssetPath) const
    {
        // Resolving is the same for reading and writing assets.
        return _CreateIdentifier(assetPath, anchorAssetPath);
    }

    ArResolvedPath USD_DepoArResolver::_Resolve(
        const std::string& assetPath) const
    {
        ArResolvedPath newpath = _ResolveForNewAsset(assetPath);

        return TfPathExists(newpath) ? newpath : ArResolvedPath();
    }

    ArResolvedPath USD_DepoArResolver::_ResolveForNewAsset(
        const std::string& assetPath) const
    {
        // std::cout << "_ResolveForNewAsset" << assetPath << std::endl;
        // if (assetPath.empty())
        // {
        //     return ArResolvedPath();
        // }
        //
        // static const std::string theTempDir(TfGetenv("HOUDINI_TEMP_DIR"));
        // std::string temp_dir = theTempDir;
        //
        // const USD_DepoResolverContext* ctx =
        //     _GetCurrentContextObject<USD_DepoResolverContext>();
        // if (ctx && !ctx->getTmpDir().empty())
        //     temp_dir = ctx->getTmpDir();
        //
        // std::string newpath =
        //     TfStringCatPaths(temp_dir, assetPath.substr(DEPO_PREFIX_LEN));

        return ArResolvedPath("/home/darqfleet/kaczka.usdnc");
    }

    std::shared_ptr<ArAsset> USD_DepoArResolver::_OpenAsset(
        const ArResolvedPath& resolvedPath) const
    {
        return ArFilesystemAsset::Open(_Resolve(resolvedPath));
    }

    std::shared_ptr<ArWritableAsset> USD_DepoArResolver::_OpenAssetForWrite(
        const ArResolvedPath& resolvedPath,
        WriteMode writeMode) const
    {
        return ArFilesystemWritableAsset::Create(
            _ResolveForNewAsset(resolvedPath), writeMode);
    }

    ArResolverContext USD_DepoArResolver::_CreateContextFromString(
        const std::string& contextStr) const
    {
        std::cout << "context: " << contextStr << std::endl;
        return ArResolverContext(USD_DepoResolverContext(contextStr));
    }

    bool USD_DepoArResolver::_IsContextDependentPath(
        const std::string& assetPath) const
    {
        // If the asset path starts with "tmp://", then the resulting path will be
        // dependant on the resolver context. This should be all paths handed to
        // this resolver, but better to be safe and perform the check.
        return (assetPath.length() > DEPO_PREFIX_LEN &&
            assetPath.substr(0, DEPO_PREFIX_LEN).compare(DEPO_PREFIX) == 0);
    }

PXR_NAMESPACE_CLOSE_SCOPE
