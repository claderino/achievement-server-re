-- ===========================================================
-- Title		:	usp_InsertCompleted
-- Author		:	박세원 / Sewon Park (sphawk@ncsoft.com)
-- Create date	:	2011-08-18
-- Description	:	업적 완료를 추가한다.
-- ===========================================================
CREATE PROCEDURE dbo.usp_InsertCompleted
(
	@PcId				BIGINT,
	@AchievementId		SMALLINT,
	@AchievementStep	SMALLINT,
	@Completed			SMALLDATETIME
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
		IF (@@NESTLEVEL = 1 AND @INIT_TRANCOUNT > 0)
			RAISERROR(N'invalid initial transaction, init trancount:%d', 16, @ERR_FAILURE, @INIT_TRANCOUNT);

		-- Paramenter validity check
		IF	(@PcId IS NULL OR
			 ISNULL(@AchievementId, -1) <= 0 OR
			 ISNULL(@AchievementStep, -1) <= 0 OR
			 @Completed IS NULL)
			RAISERROR(N'invalid parameter, pcid:0x%I64x, achievement-id:%d, achievement-step:%d', 16, @ERR_FAILURE, @PcId, @AchievementId, @AchievementStep);
		
		IF	(@INIT_TRANCOUNT = 0)
			BEGIN TRAN

		BEGIN
			
			INSERT INTO dbo.Completed (
				PcId,
				AchievementId,
				AchievementStep,
				Completed,
				TakeStepReward
			)
			VALUES (
				@PcId,
				@AchievementId,
				@AchievementStep,
				@Completed,
				0
			);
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
