-- ===========================================================
-- Title		:	usp_UpdateTakeStepReward
-- Author		:	추윤식 / Choo YoonShik (soulmate@ncsoft.com)
-- Create date	:	2016-10-27
-- Description	:	TakeStepReward 필드를 변경한다.
-- ===========================================================
CREATE PROCEDURE dbo.usp_UpdateTakeStepReward
(
	@PcId				BIGINT,
	@AchievementId		SMALLINT,
	@RewardStep			SMALLINT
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
			 ISNULL(@AchievementId, -1) <= 0 OR
			 ISNULL(@RewardStep, -1) <= 0)
			RAISERROR(N'invalid parameter, pcid:0x%I64x, achievement-id:%d, reward-step:%d', 16, @ERR_FAILURE, @PcId, @AchievementId, @RewardStep);

		IF	(@INIT_TRANCOUNT = 0)
			BEGIN TRAN

		BEGIN
		
			DECLARE @AchievementStep SMALLINT
			SET @AchievementStep = (
				SELECT	AchievementStep
				FROM	dbo.Completed
				WHERE	PcId = @PcId
					AND	AchievementId = @AchievementId
			)
			
			IF (@AchievementStep < @RewardStep)
				RAISERROR(N'RewardStep cannot be bigger than AchievementStep, pcid:0x%I64x, achievement-id:%d, achievement-step:%d, reward-step:%d', 16, @ERR_FAILURE, @PcId, @AchievementId, @AchievementStep, @RewardStep);

			UPDATE	dbo.Completed
			SET		TakeStepReward		= @RewardStep		-- 업적보상
			WHERE	PcId				= @PcId				-- PcId
			AND		AchievementId		= @AchievementId;	-- 업적 ID

			IF (@@ROWCOUNT != 1)
				RAISERROR(N'no such achievement, pcid:0x%I64x, achievement-id:%d, reward-step:%d', 16, @ERR_FAILURE, @PcId, @AchievementId, @RewardStep);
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
