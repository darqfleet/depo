#ifndef __USD_DEPOARRESOLVER_H__
#define __USD_DEPOARRESOLVER_H__

#include <pxr/pxr.h>
#include <pxr/usd/ar/resolver.h>
#include <pxr/base/vt/value.h>

PXR_NAMESPACE_OPEN_SCOPE
    class USD_DepoArResolver : public ArResolver
    {
    public:
        USD_DepoArResolver();
        ~USD_DepoArResolver() override;

    protected:
        std::string _CreateIdentifier(
            const std::string& assetPath,
            const ArResolvedPath& anchorAssetPath) const override;

        std::string _CreateIdentifierForNewAsset(
            const std::string& assetPath,
            const ArResolvedPath& anchorAssetPath) const override;

        ArResolvedPath _Resolve(
            const std::string& assetPath) const override;

        ArResolvedPath _ResolveForNewAsset(
            const std::string& assetPath) const override;

        std::shared_ptr<ArAsset> _OpenAsset(
            const ArResolvedPath& resolvedPath) const override;

        std::shared_ptr<ArWritableAsset>
        _OpenAssetForWrite(
            const ArResolvedPath& resolvedPath,
            WriteMode writeMode) const override;

        ArResolverContext _CreateContextFromString(
            const std::string& contextStr) const override;

        bool _IsContextDependentPath(
            const std::string& assetPath) const override;
    };

PXR_NAMESPACE_CLOSE_SCOPE

#endif // __USD_TMPARRESOLVER_H__
