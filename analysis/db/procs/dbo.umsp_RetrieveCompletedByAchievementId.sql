-- ===========================================================
-- Title		:	umsp_RetrieveCompletedByAchievementId
-- Author		:	Youngsu Cho (zerosu@ncsoft.com)
-- Create date	:	2015-09-22
-- Description	:	캐릭터 업적 완료 내역을 조회한다.(업적ID 별)
-- ===========================================================
CREATE PROCEDURE dbo.umsp_RetrieveCompletedByAchievementId
(
	@PcId				BIGINT,
	@AchievementId1		SMALLINT,
	@AchievementId2		SMALLINT	= NULL,
	@AchievementId3		SMALLINT	= NULL,
	@AchievementId4		SMALLINT	= NULL,
	@AchievementId5		SMALLINT	= NULL,
	@AchievementId6		SMALLINT	= NULL,
	@AchievementId7		SMALLINT	= NULL,
	@AchievementId8		SMALLINT	= NULL,
	@AchievementId9		SMALLINT	= NULL,
	@AchievementId10	SMALLINT	= NULL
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
		IF	(		ISNULL(@PcId,			-1) < 1
				OR	ISNULL(@AchievementId1, -1) < 1
				OR	(@AchievementId2			IS NOT NULL AND @AchievementId2		< 1)
				OR	(@AchievementId3			IS NOT NULL AND @AchievementId3		< 1)
				OR	(@AchievementId4			IS NOT NULL AND @AchievementId4		< 1)
				OR	(@AchievementId5			IS NOT NULL AND @AchievementId5		< 1)
				OR	(@AchievementId6			IS NOT NULL AND @AchievementId6		< 1)
				OR	(@AchievementId7			IS NOT NULL AND @AchievementId7		< 1)
				OR	(@AchievementId8			IS NOT NULL AND @AchievementId8		< 1)
				OR	(@AchievementId9			IS NOT NULL AND @AchievementId9		< 1)
				OR	(@AchievementId10			IS NOT NULL AND @AchievementId10	< 1)
				
			)
			RAISERROR(N'invalid parameter, pcid:0x%I64X, achievementId1:%d, achievementId2:%d, achievementId3:%d, achievementId4:%d, achievementId5:%d, achievementId6:%d, achievementId7:%d, achievementId8:%d, achievementId9:%d, achievementId10:%d, ',
						16, @ERR_FAILURE, @PcId, @AchievementId1, @AchievementId2, @AchievementId3, @AchievementId4, @AchievementId5, @AchievementId6, @AchievementId7, @AchievementId8, @AchievementId9, @AchievementId10);

		BEGIN
			SELECT	AchievementId,
					AchievementStep,
					Completed
			FROM	dbo.Completed
			WITH	(READUNCOMMITTED, INDEX(PK_Completed))
			WHERE	PcId = @PcId
			AND		AchievementId	IN	(	SELECT	AchievementId
											FROM	(	VALUES
														(@AchievementId1), (@AchievementId2), (@AchievementId3), (@AchievementId4), (@AchievementId5),
														(@AchievementId6), (@AchievementId7), (@AchievementId8), (@AchievementId9), (@AchievementId10)
													) AS Parameter
													(
														AchievementId
													)
											WHERE AchievementId IS NOT NULL	
										);
		END
		
		RETURN @ERR_SUCCESS;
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
