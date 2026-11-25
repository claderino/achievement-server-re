-- ===========================================================
-- Title		:	usp_DeleteCompleted
-- Author		:	박세원 / Sewon Park (sphawk@ncsoft.com)
-- Create date	:	2013-09-05
-- Description	:	완료된 업적을 삭제합니다. (개발용/빌더 커맨드용입니다)
-- ===========================================================
CREATE PROCEDURE dbo.usp_DeleteCompleted
(
	@PcId				BIGINT,
	@AchievementId		SMALLINT
)
AS
BEGIN
	SET NOCOUNT, XACT_ABORT ON;

	DECLARE	@INIT_TRANCOUNT		INT	= @@TRANCOUNT,
			-- Error Code
			@ERR_SUCCESS		INT = 0,
			@ERR_FAILURE		INT = 1;

	BEGIN TRY
		-- Transaction validity check
		IF	(@@NESTLEVEL = 1 AND @INIT_TRANCOUNT > 0)
			RAISERROR(N'invalid initial transaction, init trancount:%d', 16, @ERR_FAILURE, @INIT_TRANCOUNT);

		-- Paramenter validity check
		IF	(@PcId IS NULL OR
			 ISNULL(@AchievementId, -1) <= 0)
			RAISERROR(N'invalid parameter, pcid:0x%I64x, achievement-id:%d', 16, @ERR_FAILURE, @PcId, @AchievementId);

		IF	(@INIT_TRANCOUNT = 0)
			BEGIN TRAN

		BEGIN

			DELETE	
			FROM	dbo.Completed
			WHERE	PcId			= @PcId					-- PcId
			AND		AchievementId	= @AchievementId;		-- 업적 ID

		END

		IF	(@INIT_TRANCOUNT = 0)
			COMMIT;
		
		RETURN	@ERR_SUCCESS;
	END TRY
	BEGIN CATCH
		IF	(XACT_STATE() != 0 AND @INIT_TRANCOUNT = 0)	BEGIN
			ROLLBACK;
			EXEC dbo.usp_LogError;
		END
		
		DECLARE	@ERR_NUMBER		INT				= ERROR_NUMBER(),
				@ERR_SEVERITY	INT				= ERROR_SEVERITY(),
				@ERR_STATE		INT				= ERROR_STATE(),
				@ERR_PROCEDURE	NVARCHAR(126)	= ERROR_PROCEDURE(),
				@ERR_MESSAGE	NVARCHAR(2048)	= ERROR_MESSAGE(),
				@ERR_CODE		INT				= @ERR_FAILURE;
		
		IF	(@ERR_NUMBER >= 50000)	BEGIN
			IF	(@ERR_PROCEDURE = OBJECT_NAME(@@PROCID))
				SET	@ERR_CODE = @ERR_STATE;
		END
		
		IF	(@@NESTLEVEL = 1)
			RAISERROR(N'[%s], %s', @ERR_SEVERITY, @ERR_CODE, @ERR_PROCEDURE, @ERR_MESSAGE);
		ELSE
			RAISERROR(@ERR_MESSAGE, @ERR_SEVERITY, @ERR_CODE);
		
		RETURN	@ERR_CODE;
	END CATCH
END
